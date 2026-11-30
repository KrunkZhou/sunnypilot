import hashlib
from datetime import UTC, datetime, timedelta

import pytest

from openpilot.sunnypilot.sms_forwarder.modem import StoredPDU
from openpilot.sunnypilot.sms_forwarder.pdu import ConcatInfo, DecodedPDU
from openpilot.sunnypilot.sms_forwarder.store import MessageStore


ICCID = "8912345678901234567"
OTHER_ICCID = "8999999999999999999"
NOW = datetime(2026, 8, 29, 1, 15, 34, tzinfo=UTC)
SENT = datetime(2026, 8, 29, 1, 15, 30, tzinfo=UTC)


def stored(label: str, storage: str = "SM", index: int = 1) -> StoredPDU:
  raw = label.encode().hex()
  return StoredPDU(storage, index, raw, hashlib.sha256(bytes.fromhex(raw)).hexdigest())


def decoded(body: str, concat: ConcatInfo | None = None) -> DecodedPDU:
  return DecodedPDU(sender="+14165551234", sent_at=SENT, body=body, concat=concat)


def test_deduplication_and_restart_recovery(tmp_path) -> None:
  path = tmp_path / "queue.sqlite3"
  store = MessageStore(str(path))
  first = stored("same PDU", "SM", 1)
  assert store.add_pdu(first, decoded("hello"), ICCID, NOW)
  assert not store.add_pdu(stored("same PDU", "ME", 2), decoded("hello"), ICCID, NOW)
  pending = store.pending()
  assert len(pending) == 1 and pending[0].body == "hello"
  assert store.counts() == (1, 1, 0)
  store.close()

  reopened = MessageStore(str(path))
  assert [message.message_id for message in reopened.pending()] == [pending[0].message_id]
  assert len(reopened.cleanup_messages()) == 0
  reopened.close()


def test_identical_pdu_on_different_sims_is_not_deduplicated(tmp_path) -> None:
  store = MessageStore(str(tmp_path / "queue.sqlite3"))
  pdu = stored("same PDU")
  assert store.add_pdu(pdu, decoded("first SIM"), ICCID, NOW)
  assert store.add_pdu(pdu, decoded("second SIM"), "8999999999999999999", NOW)
  assert {message.body for message in store.pending()} == {"first SIM", "second SIM"}
  store.close()


def test_incomplete_and_complete_multipart_reassembly(tmp_path) -> None:
  store = MessageStore(str(tmp_path / "queue.sqlite3"))
  part_one = ConcatInfo(reference=82, reference_bits=8, total=2, sequence=1)
  part_two = ConcatInfo(reference=82, reference_bits=8, total=2, sequence=2)
  store.add_pdu(stored("part one", index=4), decoded("Hello ", part_one), ICCID, NOW)
  assert store.counts() == (1, 0, 0)
  store.add_pdu(stored("part two", index=5), decoded("world", part_two), ICCID, NOW)
  messages = store.pending()
  assert len(messages) == 1
  assert messages[0].body == "Hello world"
  assert messages[0].parts == 2
  store.close()


def test_acknowledgement_waits_for_all_modem_locations(tmp_path) -> None:
  store = MessageStore(str(tmp_path / "queue.sqlite3"))
  pdu = stored("same PDU", "SM", 1)
  store.add_pdu(pdu, decoded("hello"), ICCID, NOW)
  store.add_pdu(stored("same PDU", "ME", 2), decoded("hello"), ICCID, NOW)
  message_id = store.pending()[0].message_id
  store.mark_acknowledged([message_id])
  cleanup = store.cleanup_messages()[0]
  assert {(location.storage, location.index) for location in cleanup.locations} == {("SM", 1), ("ME", 2)}
  store.discard_location(cleanup.locations[0])
  assert not store.finish_cleanup(message_id)
  store.discard_location(cleanup.locations[1])
  assert store.finish_cleanup(message_id)
  assert store.counts() == (0, 0, 0)
  store.close()


def acknowledge_and_clean(store: MessageStore) -> None:
  store.mark_acknowledged([message.message_id for message in store.pending()])
  for message in store.cleanup_messages():
    for location in message.locations:
      store.discard_location(location)
    assert store.finish_cleanup(message.message_id)


def remove_history_for_legacy_fixture(store: MessageStore) -> None:
  store.connection.executescript("DROP TABLE replay_locations; DROP TABLE pdu_history;")
  store.close()


def test_acknowledged_fingerprint_survives_cleanup_and_restart(tmp_path) -> None:
  path = tmp_path / "queue.sqlite3"
  store = MessageStore(str(path))
  pdu = stored("acknowledged text", "SM", 4)
  store.add_pdu(pdu, decoded("hello"), ICCID, NOW)
  acknowledge_and_clean(store)
  assert store.counts() == (0, 0, 0)
  store.close()

  reopened = MessageStore(str(path))
  assert not reopened.add_pdu(pdu, decoded("hello"), ICCID, NOW + timedelta(days=2))
  assert reopened.pending() == []
  assert reopened.counts() == (0, 0, 0)
  replay = reopened.replay_cleanup_locations()
  assert len(replay) == 1 and replay[0].digest == pdu.digest
  reopened.discard_location(replay[0])
  assert reopened.replay_cleanup_locations() == []
  assert reopened.connection.execute("SELECT acknowledged FROM pdu_history").fetchone()[0] == 1
  reopened.close()


def test_acknowledged_multipart_fragment_on_new_sim_needs_no_reassembly(tmp_path) -> None:
  path = tmp_path / "queue.sqlite3"
  store = MessageStore(str(path))
  for sequence in range(1, 8):
    store.add_pdu(stored(f"part {sequence}", "ME", sequence),
                  decoded(str(sequence), ConcatInfo(82, 8, 7, sequence)), ICCID, NOW)
  acknowledge_and_clean(store)
  store.close()

  reopened = MessageStore(str(path))
  fragment = stored("part 7", "ME", 238)
  assert not reopened.add_pdu(fragment, decoded("7", ConcatInfo(82, 8, 7, 7)), OTHER_ICCID, NOW + timedelta(days=27))
  assert reopened.counts() == (0, 0, 0)
  replay = reopened.replay_cleanup_locations()
  assert len(replay) == 1 and replay[0].sim_iccid == ICCID and replay[0].index == 238
  reopened.close()


def test_acknowledged_sm_does_not_suppress_different_sim_sm(tmp_path) -> None:
  store = MessageStore(str(tmp_path / "queue.sqlite3"))
  pdu = stored("same SMS bytes", "SM", 1)
  store.add_pdu(pdu, decoded("hello"), ICCID, NOW)
  acknowledge_and_clean(store)
  assert store.add_pdu(pdu, decoded("hello"), OTHER_ICCID, NOW + timedelta(days=1))
  assert [message.sim_iccid for message in store.pending()] == [OTHER_ICCID]
  assert store.replay_cleanup_locations() == []
  store.close()


def test_complete_pending_me_keeps_owner_after_sim_change(tmp_path) -> None:
  store = MessageStore(str(tmp_path / "queue.sqlite3"))
  for sequence in (1, 2):
    store.add_pdu(stored(f"complete {sequence}", "ME", sequence),
                  decoded(str(sequence), ConcatInfo(82, 8, 2, sequence)), ICCID, NOW)
  original = store.pending()[0]
  for sequence in (1, 2):
    assert not store.add_pdu(stored(f"complete {sequence}", "ME", sequence),
                             decoded(str(sequence), ConcatInfo(82, 8, 2, sequence)), OTHER_ICCID, NOW + timedelta(days=1))
  assert store.pending() == [original]
  assert store.counts() == (2, 1, 0)
  acknowledge_and_clean(store)
  assert store.counts() == (0, 0, 0)
  store.close()


def test_incomplete_me_finishes_after_sim_change_without_replaying_old_alias(tmp_path) -> None:
  store = MessageStore(str(tmp_path / "queue.sqlite3"))
  first = stored("incomplete 1", "ME", 1)
  second = stored("incomplete 2", "ME", 2)
  one, two = decoded("hello ", ConcatInfo(82, 8, 2, 1)), decoded("world", ConcatInfo(82, 8, 2, 2))
  store.add_pdu(first, one, ICCID, NOW)
  store.add_pdu(second, two, OTHER_ICCID, NOW + timedelta(days=1))
  store.add_pdu(first, one, OTHER_ICCID, NOW + timedelta(days=1))
  pending = store.pending()
  assert len(pending) == 1 and pending[0].body == "hello world" and pending[0].sim_iccid == OTHER_ICCID
  acknowledge_and_clean(store)
  assert not store.add_pdu(second, two, ICCID, NOW + timedelta(days=2))
  assert not store.add_pdu(first, one, ICCID, NOW + timedelta(days=2))
  # The original incomplete row stays preserved but cannot resurrect an outbox.
  store.add_pdu(stored("unrelated", "ME", 3), decoded("new message"), ICCID, NOW + timedelta(days=2))
  assert [message.body for message in store.pending()] == ["new message"]
  assert len(store.replay_cleanup_locations()) == 2
  store.close()


def test_reused_me_slot_never_inherits_acknowledgement(tmp_path) -> None:
  store = MessageStore(str(tmp_path / "queue.sqlite3"))
  old = stored("old", "ME", 1)
  store.add_pdu(old, decoded("old"), ICCID, NOW)
  acknowledge_and_clean(store)
  store.add_pdu(old, decoded("old"), OTHER_ICCID, NOW + timedelta(days=1))
  assert len(store.replay_cleanup_locations()) == 1
  assert store.add_pdu(stored("new", "ME", 1), decoded("new"), OTHER_ICCID, NOW + timedelta(days=1))
  assert store.replay_cleanup_locations() == []
  assert [message.body for message in store.pending()] == ["new"]
  store.close()


def test_upgrade_keeps_ack_proof_after_some_locations_were_removed(tmp_path) -> None:
  path = tmp_path / "queue.sqlite3"
  store = MessageStore(str(path))
  for sequence in (1, 2):
    store.add_pdu(stored(f"legacy {sequence}", "ME", sequence),
                  decoded(str(sequence), ConcatInfo(82, 8, 2, sequence)), ICCID, NOW)
  store.mark_acknowledged([store.pending()[0].message_id])
  store.discard_location(store.cleanup_messages()[0].locations[0])
  remove_history_for_legacy_fixture(store)

  reopened = MessageStore(str(path))
  assert not reopened.add_pdu(stored("legacy 1", "ME", 238),
                              decoded("1", ConcatInfo(82, 8, 2, 1)), OTHER_ICCID, NOW + timedelta(days=27))
  assert reopened.pending() == []
  assert reopened.replay_cleanup_locations()[0].sim_iccid == ICCID
  reopened.close()


def test_upgrade_never_assumes_unknown_legacy_fragments_were_acknowledged(tmp_path) -> None:
  path = tmp_path / "queue.sqlite3"
  store = MessageStore(str(path))
  for iccid in (ICCID, OTHER_ICCID):
    store.add_pdu(stored("legacy unknown 1", "ME", 1), decoded("1", ConcatInfo(82, 8, 2, 1)), iccid, NOW)
  remove_history_for_legacy_fixture(store)

  reopened = MessageStore(str(path))
  assert reopened.counts() == (2, 0, 0)
  assert reopened.connection.execute("SELECT SUM(acknowledged) FROM pdu_history").fetchone()[0] == 0
  assert reopened.replay_cleanup_locations() == []
  reopened.add_pdu(stored("legacy unknown 2", "ME", 2), decoded("2", ConcatInfo(82, 8, 2, 2)), OTHER_ICCID, NOW)
  assert [message.body for message in reopened.pending()] == ["12"]
  reopened.close()


@pytest.mark.parametrize("different_second_part", [False, True])
def test_legacy_complete_alias_needs_acknowledgement_of_every_exact_part(tmp_path, different_second_part) -> None:
  path = tmp_path / "queue.sqlite3"
  store = MessageStore(str(path))
  for sequence in (1, 2):
    store.add_pdu(stored(f"legacy complete {sequence}", "ME", sequence),
                  decoded(str(sequence), ConcatInfo(82, 8, 2, sequence)), ICCID, NOW)
  original_id = store.pending()[0].message_id
  alias_id = hashlib.sha256(b"legacy other SIM message").hexdigest()
  different_digest = stored("different second part").digest
  # Simulate the old queue schema's complete duplicate under another SIM.
  with store.connection:
    store.connection.execute(
      """
      INSERT INTO outbox (message_id, sim_iccid, sender, sent_at, received_at, body, parts)
      SELECT ?, ?, sender, sent_at, received_at, ?, parts FROM outbox WHERE message_id=?
      """,
      (alias_id, OTHER_ICCID, "1X" if different_second_part else "12", original_id),
    )
    store.connection.execute(
      """
      INSERT INTO parts (digest, sim_iccid, sender, sent_at, received_at, body,
                         concat_reference, concat_reference_bits, part_number, part_count, message_id)
      SELECT CASE WHEN ? AND part_number=2 THEN ? ELSE digest END, ?, sender, sent_at, received_at,
             CASE WHEN ? AND part_number=2 THEN 'X' ELSE body END,
             concat_reference, concat_reference_bits, part_number, part_count, ?
      FROM parts WHERE message_id=?
      """,
      (different_second_part, different_digest, OTHER_ICCID, different_second_part, alias_id, original_id),
    )
    store.connection.execute(
      "INSERT INTO locations SELECT sim_iccid, 'ME', part_number, digest FROM parts WHERE message_id=?", (alias_id,),
    )
  remove_history_for_legacy_fixture(store)

  reopened = MessageStore(str(path))
  assert len(reopened.pending()) == 2
  reopened.mark_acknowledged([original_id])
  assert [message.message_id for message in reopened.pending()] == ([alias_id] if different_second_part else [])
  reopened.close()


def test_legacy_incomplete_alias_cannot_reassemble_acknowledged_fragments(tmp_path) -> None:
  path = tmp_path / "queue.sqlite3"
  store = MessageStore(str(path))
  first = stored("legacy alias 1", "ME", 1)
  store.add_pdu(first, decoded("1", ConcatInfo(82, 8, 2, 1)), ICCID, NOW)
  store.add_pdu(first, decoded("1", ConcatInfo(82, 8, 2, 1)), OTHER_ICCID, NOW + timedelta(days=1))
  store.add_pdu(stored("legacy alias 2", "ME", 2), decoded("2", ConcatInfo(82, 8, 2, 2)), OTHER_ICCID, NOW + timedelta(days=1))
  store.mark_acknowledged([store.pending()[0].message_id])
  with store.connection:
    store.connection.execute("INSERT INTO locations VALUES (?, 'ME', 1, ?)", (ICCID, first.digest))
  remove_history_for_legacy_fixture(store)

  reopened = MessageStore(str(path))
  # A newly seen fragment with a different digest must not combine with the
  # old first part, whose exact bytes have already been acknowledged elsewhere.
  reopened.add_pdu(stored("unseen legacy alias 2", "ME", 3), decoded("X", ConcatInfo(82, 8, 2, 2)), ICCID, NOW + timedelta(days=2))
  assert reopened.pending() == []
  assert reopened.connection.execute("SELECT COUNT(*) FROM parts WHERE sim_iccid=?", (ICCID,)).fetchone()[0] == 2
  reopened.close()
