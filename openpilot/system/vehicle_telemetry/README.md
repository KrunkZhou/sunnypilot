# Vehicle telemetry

Primary Athena supervises an optional telemetry child process hosting a passive
CAN collector and an HTTP batch uploader. They start before its WebSocket
connection attempt, keep running through disconnections, and never participate
in driving CAN health. Collection adds no cereal service/schema, Params key or
native binary change. `getVehicleState()` reads the worker's latest validated
snapshot; uncertain fresh timestamps are never exposed.

The MQB adapter supports identified Volkswagen MQB platforms, including
`AUDI_A3_MK3`, on `CanBus.pt` (including bus offsets). It reads odometer km from
`Kombi_02.KBI_Kilometerstand`, fuel liters from valid high-resolution
`Kombi_03.KBI_Tankinhalt_hochaufl` with `Kombi_02.KBI_Inhalt_Tank` fallback, and
native percentage from `Kombi_03.KBI_Tankfuellstand_Prozent`. Received frames,
lengths, faults and sentinels are checked; genuine zero is valid. No tank capacity
or estimated range is inferred. Hardware validation on the 2020 Audi A3 8V
gateway setup remains required.

The Tesla adapter supports an identified `TESLA_MODEL_3`. It reads the UI battery
percentage from Vehicle CAN `0x292 BMS_socStatus.BMS_socUI` and the odometer in km
from `0x5F3 UI_odo.UI_odometer`, on `CANBUS.vehicle` (bus 1). The definitions are
pinned in `tesla_model3_vehicle.dbc`; the Vehicle-bus odometer mapping is verified
against the Model 3 signal definitions for Tesla firmware 2025.20.8 and
2026.26.6.5. This is not the Chassis-bus `0x3F3` odometer. Readings require complete,
recent frames; out-of-range battery values and the odometer's all-ones unavailable
value are rejected. Genuine zero remains valid. No range, usable capacity, or
distance accumulated from vehicle speed is substituted for these measurements.

The harness must expose these Vehicle CAN messages. A party-only connection or
firmware that does not publish this odometer mapping leaves the corresponding
metric unavailable. The adapter sends no CAN requests and adds no driving-parser
subscriptions. Model Y/X and other Tesla mappings are not enabled by this adapter.
Packed-frame tests validate decoding and delivery; on-vehicle visibility and
agreement with the Tesla display still need verification.

## Clocks and storage

Measurements use Linux `CLOCK_BOOTTIME` and the kernel boot ID. Native CAN
timestamps already use that clock. Python GPS messages use `CLOCK_MONOTONIC` and
are explicitly normalized with a clock sample bracket of at most 50 ms. Valid,
fresh GPS measurements need two advancing consistent UTC observations at least
one second apart. OS NTP synchronization requires two observations at least five
seconds apart. A plausible wall date alone is insufficient. Wall-clock steps over
two seconds revoke trust until synchronization is re-established.

Only UTC-corrected data is stored durably in
`/data/rtzs/vehicle_telemetry/outbox.sqlite3`. Unresolved measurements and segment
checkpoints remain boot-tagged in `/dev/shm/vehicle_telemetry/staging.sqlite3`:
worker restarts recover them, device reboots discard them. A confirmed anchor
maps all measurements from the same boot using elapsed time, including suspend.
First valid readings, 30-second updates, trust recovery and segment transitions
checkpoint data. Trusted unfinished-segment checkpoints are durable separately
from ready uploads; after a power loss their original corrected times are
finalized without rebasing onto the next boot. An abrupt power loss may lose
measurements since the last checkpoint.

`CurrentRoute` plus actual native logger `rlog.lock` paths identify segments.
One immutable record is finalized per segment. Queue data survives route cleanup
and firmware/device restart. The SQLite database owns the ordering high-water
mark and cached readings; existing metadata is preserved when it is reopened.
Epochs and sequences are persistent counters independent of UTC. Fresh databases
start their counters at zero; preserve the existing database when relocating data.

The upload worker reads the device-authenticated server ordering watermark at
startup, every five minutes, and after reconnecting. If local counters fell
behind (for example after recreating or relocating the database), one SQLite
transaction advances the epoch above the server's watermark. Only subsequent
observations use the recovered order: cached readings, staged/checkpointed
records, queued payloads and their digests/timestamps are never rewritten. The
probe runs even with an empty queue. Transient failures retry with boot-relative
backoff; older servers without this endpoint and authentication failures retry
hourly while normal batch delivery continues. Restored clock trust or Athena
connectivity also wakes an authentication retry.

Deploy RTZS's `GET /v1/devices/:dongle_id/vehicle-telemetry/ordering` support before
this firmware. Home recovers after the next valid snapshot is published and
refreshed or uploaded. A worker restarted while parked retains last-known
readings until current-trip selection and clock synchronization permit a new
snapshot; advancing the counter alone does not invent a fresh measurement.

## Delivery

`battery_percent` is an optional metric in the existing version-1 snapshot, with
a range of 0–100. It uses the same per-reading UTC timestamp and source as fuel
and odometer. The three original metric fields remain required; Audi snapshots
omit battery and keep their original wire format. Older cached snapshots and
queued payloads remain valid and are not rewritten. Deploy RTZS with optional
battery validation, storage and display support before uploading Tesla snapshots;
older strict servers reject the new field.

`POST /v1/devices/:dongle_id/vehicle-telemetry/batch` uses the primary device JWT.
Batches contain at most 100 records and 1 MiB, with stored payload JSON embedded
verbatim so its SHA-256 digest is stable across retries. Matching accepted or
duplicate acknowledgements retire payloads; small ID/digest receipts prevent
reconstruction after interrupted staging cleanup. Rejected records are
quarantined. Missing or malformed acknowledgements retain the data.

Claims and retries use boot-relative deadlines and are recovered across reboot.
Transient retries back off with jitter from 5 seconds to 1 hour; authentication
and unsupported-server errors recheck hourly. Clock trust recovery and Athena
reconnection clear pending retry delays. Successful batches drain immediately.
Redirects are disabled, response bodies are bounded, and `Retry-After` is honored.
There is no automatic age/quota eviction; storage errors are reported and retain
existing records. Deploy compatible RTZS batch support before this firmware.

Run host tests with `PYTHONPATH=.:opendbc_repo python -m unittest discover -s
openpilot/system/vehicle_telemetry/tests`. Native IPC validation additionally
requires the ARM/Linux runtime matching the supplied binaries.
