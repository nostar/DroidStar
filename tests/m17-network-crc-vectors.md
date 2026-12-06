# M17 UDP voice CRC vectors

These synthetic frames use stream ID 0x1f29 and the same link setup data.
The first carries an illustrative payload and frame counter 0. The second
uses a Codec2 3200 silence payload and the end-of-transmission bit in frame
counter 0x8001. Each input is exactly the first 52 bytes of the UDP frame.

Run with Python 3 to reproduce the two expected CRCs and check the full
54-byte frames. When checking a DroidStar UDP capture, use the first
52 bytes from each captured frame in place of the synthetic inputs.

```python
def m17_crc(data):
    crc = 0xFFFF
    for byte in data:
        crc ^= byte << 8
        for _ in range(8):
            crc = ((crc << 1) ^ (0x5935 if crc & 0x8000 else 0)) & 0xFFFF
    return crc

header = "4d3137201f291dce4542bede17d7d57efefa0005" + "00" * 14
vectors = [
    ("voice", header + "0000000102030405060708090a0b0c0d0e0f", "3193"),
    ("EOT", header + "8001010009439ce42108010009439ce42108", "8b56"),
]

for name, prefix_hex, expected in vectors:
    prefix = bytes.fromhex(prefix_hex)
    frame = prefix + bytes.fromhex(expected)
    assert len(prefix) == 52 and len(frame) == 54
    assert m17_crc(prefix) == int(expected, 16)
    assert m17_crc(frame) == 0
    assert m17_crc(prefix[6:34]) == 0x7F91
    print(name, frame.hex())
```

The shared 0x7f91 link-setup CRC does not cover either frame's counter
or payload. For UDP voice the expected trailer is 0x3193 or 0x8b56,
respectively.
