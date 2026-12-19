# kynrek fork releases

Unofficial builds of ManaGunZ from github.com/kynrek/ManaGunZ. Upstream is Zarh/ManaGunZ.
Each release installs over the official ManaGunZ (same title ID).

## v1.42-kynrek.2 (2026-12-18)
- Fix: a decrypted Blu-ray dump could fail with "establish_session_keys failed" / "failed to get_keys"
  although 3Dump.bin was valid. The SEND KEY header sent to the drive had three uninitialised bytes.
  (Upstream PR Zarh/ManaGunZ#153.)
- Add: buttons from every connected pad are read, so webMAN MOD's virtual pad (/pad.ps3) can drive
  ManaGunZ while a real controller is connected. (Branch virtual-pad-input.)

## v1.42-kynrek.1 (2026-11-26)
- Key dumping and decrypted Blu-ray dumps on 4.90+ CFW (upstream PR Zarh/ManaGunZ#153).
- Dump straight to a PC over the network with ps3netsrv, /net0:/ (upstream PR Zarh/ManaGunZ#154).
- Font size option for the settings menu.
