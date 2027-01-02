# Engineering log

This file records repository-level engineering changes and evidence. A documentation update is not proof of a physical test.

## 2027-01-02 - Documentation and verification baseline

### Changes

- Clarified that the current firmware is a manual-drive baseline, not an autonomous system.
- Added an explicit distinction between implemented code and hardware behaviour that remains unverified.
- Expanded the wiring guide with a pre-power electrical checklist.
- Clarified serial command format, valid speed range, and fail-safe limitations.
- Added measurable pass criteria to the bring-up test plan.
- Expanded troubleshooting for power, link-loss, and motor-stop faults.

### Verification status

- [ ] Compile UNO firmware
- [ ] Compile ESP32 firmware
- [ ] Verify Wi-Fi controller on hardware
- [ ] Verify all four drive directions with wheels raised
- [ ] Verify stop-on-release
- [ ] Verify 750 ms command-loss timeout
- [ ] Complete low-speed ground test

**Evidence policy:** mark a test complete only after it has been run on the physical rover and its result has been recorded. Until then, firmware and wiring remain unvalidated on hardware.
