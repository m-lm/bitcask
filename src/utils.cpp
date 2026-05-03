#include "bitcask/utils.h"
#include <cstdint>
#include <cstddef>

static std::uint32_t CRCTable[256];

// Initialization by multiple threads is redundant, but safe.
void CRC32_init(void)
{
	std::uint32_t crc32 = 1;
    // C guarantees CRCTable[0] = 0 already.
	for (unsigned int i = 128; i; i >>= 1) {
		crc32 = (crc32 >> 1) ^ (crc32 & 1 ? 0xedb88320 : 0);
		for (unsigned int j = 0; j < 256; j += 2*i)
        	CRCTable[i + j] = crc32 ^ CRCTable[j];
	}
}

std::uint32_t CRC32(const std::uint8_t data[], std::size_t data_length)
{
	std::uint32_t crc32 = 0xFFFFFFFFu;

	if (CRCTable[255] == 0)
		CRC32_init();
	
	for (size_t i = 0; i < data_length; i++) {
		crc32 ^= data[i];
		crc32 = (crc32 >> 8) ^ CRCTable[crc32 & 0xFF];
	}
	
	// Finalize the CRC-32 value by inverting all the bits
	crc32 ^= 0xFFFFFFFFu;
	return crc32;
}