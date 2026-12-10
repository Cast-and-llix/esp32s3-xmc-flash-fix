// Replacement for is_xmc_chip_strict() in
// components/bootloader_support/bootloader_flash/src/bootloader_flash.c
// (ESP-IDF v6.1.1). Only the "mfid == 0x70" branch is new.

static IRAM_ATTR bool is_xmc_chip_strict(uint32_t rdid)
{
    uint32_t vendor_id = BYTESHIFT(rdid, 2);
    uint32_t mfid = BYTESHIFT(rdid, 1);
    uint32_t cpid = BYTESHIFT(rdid, 0);

    // xmc vendor id begin with 0x46 means that it's a D-series chip
    // which did not need the startup flow
    if (vendor_id == 0x46) {
        return true;
    }

    if (vendor_id != XMC_VENDOR_ID_1) {
        return false;
    }

    bool matched = false;
    if (mfid == 0x40) {
        if (cpid >= 0x13 && cpid <= 0x20) {
            matched = true;
        }
    } else if (mfid == 0x41) {
        if (cpid >= 0x17 && cpid <= 0x20) {
            matched = true;
        }
    } else if (mfid == 0x50) {
        if (cpid >= 0x15 && cpid <= 0x16) {
            matched =  true;
        }
    } else if (mfid == 0x70) {
        if (cpid >= 0x17 && cpid <= 0x20) {
            matched = true;
        }
    }
    return matched;
}
