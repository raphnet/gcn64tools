#ifndef _mempak_gcn64usb_h__
#define _mempak_gcn64usb_h__

#include "mempak.h"

uint16_t pak_address_crc( uint16_t address );
uint8_t pak_data_crc( const uint8_t *data, int n );

int gcn64lib_mempak_detect(rnt_hdl_t hdl, unsigned char channel);

/**
 * Try to identify the number of 32-KiB banks present in the mempak
 * (1, 4, 16 or 32 banks, ie. 256 kb, 1 Mb, 4 Mb or the theoretical
 * 8 Mb maximum). Heuristic: stops at the first bank that reads back
 * uniform bytes or fails its block CRC.
 *
 * \return Number of banks detected (>= 1), or negative on error (-1: no mempak).
 */
int gcn64lib_mempak_detect_size(rnt_hdl_t hdl, unsigned char channel);
int gcn64lib_mempak_readBlock(rnt_hdl_t hdl, unsigned char channel, unsigned short addr, unsigned char dst[32]);
int gcn64lib_mempak_writeBlock(rnt_hdl_t hdl, unsigned char channel, unsigned short addr, const unsigned char data[32]);

/**
 * Download a mempak from the hardware.
 *
 * @param pak_size  Total size in bytes to read. Pass 0 to auto-detect
 *                  the pak size on the hardware (gcn64lib_mempak_detect_size).
 */
int gcn64lib_mempak_download(rnt_hdl_t hdl, int channel, mempak_structure_t **mempak,
                             int (*progressCb)(int cur_addr, void *ctx), void *ctx,
                             unsigned int pak_size);

/**
 * Upload a mempak to the hardware.
 *
 * @param pak_size  Total size in bytes to write. Pass 0 to use the size
 *                  stored in the mempak_structure_t (pak->data_size).
 */
int gcn64lib_mempak_upload(rnt_hdl_t hdl, int channel, mempak_structure_t *pak,
                           int (*progressCb)(int cur_addr, void *ctx), void *ctx,
                           unsigned int pak_size);

#endif // _mempak_gcn64usb_h__
