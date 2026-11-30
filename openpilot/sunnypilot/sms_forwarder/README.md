# Comma 4 SIM message forwarder

This service reads human-readable inbound SMS messages from the Comma 4 modem, stores them durably, and forwards them to the configured `API_HOST`. It runs automatically on Comma 4, both onroad and offroad. There is no setting or Params key.

Uploads use the same primary device key as normal API registration: RSA (`RS256`) when a complete RSA key pair is present, otherwise ECDSA (`ES256`). RTZ verifies that key against the device's registered public key. RSA-registered devices need this uploader update.

The service deliberately does not modify the main modem implementation or enable unsolicited modem notifications. It shares `/dev/shm/modem.lock`, polls `SM` and `ME` storage in PDU mode, and keeps both the modem slot and its SQLite copy until RTZ acknowledges the normalized message. The queue is stored at `/data/rtzs/sms_forwarder/queue.sqlite3`. After cleanup, it retains PDU hashes and acknowledgement metadata without message bodies, so a previously forwarded message or individual multipart fragment cannot become a new upload just because it reappears on the modem.

Storage is polled every 15 seconds. If either storage is busy or fails, readable messages from the other storage are still queued and eligible for upload; the failed storage is retried on the next poll. Due uploads run before acknowledged-message cleanup. Cleanup defers a busy or timed-out storage until the next poll while continuing with the other storage, avoiding repeated waits across its backlog. An explicit deletion error preserves that slot for retry without blocking later slots. Failed uploads retain their exponential retry delay, from 30 seconds plus jitter up to 15 minutes.

AT commands have a total deadline even when unsolicited modem output continues. Listing storage has a 30-second total budget for a backlog; individual line reads and other commands are limited to five seconds.

Cleanup also retains acknowledged messages after failed or unreadable slot reads. A read error does not establish that a slot is empty; only an explicit invalid-memory-index response establishes a missing slot. Acknowledged `ME` messages remain eligible for hash-checked cleanup after a SIM change because modem memory is shared. `SM` locations remain tied to their original SIM. Known acknowledged modem PDUs retain their original identity across SIM changes. A scan is discarded if the shared modem state reports a different SIM at its end.

Existing queues are upgraded from the evidence they still contain. Acknowledgement history already erased by an older version cannot be reconstructed, and pending legacy messages are not assumed to have been delivered. Existing duplicate records on RTZS are unchanged.

`sent_at` is the carrier timestamp encoded in the SMS PDU. `received_at` is when this forwarder first successfully reads the PDU; for multipart messages it is the latest first-read time among the parts. It is not a modem delivery timestamp. A newly collected message can therefore have an old carrier timestamp if it was already stored on the modem, a scan failed, or a missing part arrived later. Comparing these timestamps alone cannot distinguish those causes. RTZS records its own server receipt time separately.

Only SMS-DELIVER text using GSM 7-bit or UCS-2 is forwarded. Binary, MMS, provisioning, status reports, malformed PDUs, and unacknowledged incomplete multipart messages stay on the modem and are never uploaded or deleted. An exact fragment of a previously acknowledged message can be cleaned up on its own.

## Migrating to a new Sunnypilot release

The package is isolated under `openpilot/sunnypilot/sms_forwarder/`. Copy it unchanged, then reapply its single integration hook:

1. Register the `sms_forwarder` Python process and its Comma 4 predicate in `openpilot/system/manager/process_config.py`.

Host tests exercise decoding, queuing, retry decisions, and safe acknowledgement cleanup. Receiving SMS over the carrier network and deleting acknowledged modem slots must also be validated on a physical Comma 4 with a personal SIM.
