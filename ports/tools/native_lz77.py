"""Decode Nintendo's BIOS 0x10 LZ77 format for local assets."""


def unpack_with_length(data):
    if len(data) < 4 or data[0] != 0x10:
        raise ValueError("Expected Nintendo LZ77 data")
    length = int.from_bytes(data[1:4], "little")
    output = bytearray()
    position = 4
    while len(output) < length:
        flag = data[position]
        position += 1
        for bit in range(7, -1, -1):
            if len(output) == length:
                break
            if flag & (1 << bit):
                first, second = data[position:position + 2]
                position += 2
                distance = ((first & 15) << 8) + second + 1
                if distance > len(output):
                    raise ValueError("Invalid LZ77 distance")
                for _ in range(min((first >> 4) + 3, length - len(output))):
                    output.append(output[-distance])
            else:
                output.append(data[position])
                position += 1
    return bytes(output), position


def unpack(data):
    return unpack_with_length(data)[0]
