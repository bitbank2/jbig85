//
// png_to_jbg
// A command line tool to convert 1-bit PNG images to JBIG
//
// SPDX-FileCopyrightText: 2026 BitBank Software, Inc.
// SPDX-License-Identifier: GPL-2.0
//
// This tool makes use of my PNGdec library (https://github.com/bitbank2/PNGdec)
//

#include <PNGdec.h>
#include <jbig85.h>
PNG png; // static instance of class
uint8_t *pOutput;
int iOutSize;
// The threshold at which it's worth using the JBIG file
// instead of the original PNG. Defaults to 80%
#define PERCENT_THRESHOLD 80

//
// Called by the jbig85 encoder for header and compressed data output
//
static void enc_callback(uint8_t *start, size_t len, void *file)
{
    memcpy(&pOutput[iOutSize], start, len);
    iOutSize += len;
}
//
// Save an uncompressed 1-bit per pixel image as a JBIG file
//
void SaveJBIG(uint8_t *pBitmap, int cx, int cy)
{
struct jbg85_enc_state es;
int mx = -1, l0 = 0, options = JBG_TPBON;
int y, bpl;
uint8_t *s, *linebuf, *next_line, *prev_line, *prevprev_line;

    pOutput = (uint8_t *)malloc((cx * cy)/8); // allow for worst case
    iOutSize = 0;
    jbg85_enc_init(&es, cx, cy, enc_callback, NULL);
    jbg85_enc_options(&es, options, l0, mx);
    bpl = (cx+7)/8;
    s = pBitmap;
    linebuf = (uint8_t *)malloc(bpl*3);
    prev_line = NULL; prevprev_line = NULL;
    for (y=0; y<cy; y++) {
        /* Use a 3-line ring buffer, because the encoder requires that the two
         * previously supplied lines are still in memory when the next line is
         * processed. */
        next_line = linebuf + (y%3)*bpl;
        memcpy(next_line, s, bpl); // copy the current line there
        /* JBIG compress another line and write out result via call-back */
        jbg85_enc_lineout(&es, next_line, prev_line, prevprev_line);
        prevprev_line = prev_line;
        prev_line = next_line;
        s += bpl;
    } // for y
    free(linebuf);
} /* SaveJBIG() */


int main(int argc, const char * argv[]) {
    int rc;
    uint8_t *pData;
    int iInSize;
    FILE *f;
    uint8_t *pPalette;
    int bInvert = true;
    
    if (argc != 3) {
       printf("Usage: png_to_jbg <infile.png> <outfile.jbg>\n");
       printf("Return value:\n-1 = error\n 0 = not worth converting\n 1 = success (JBIG file <= 80%% of the PNG file size)\n");
       return 0;
    }
    f = fopen(argv[1],"rb"); // open input file
    if (f == NULL)
    {
        fprintf(stderr, "Unable to open file: %s\n", argv[1]);
        return -1; // bad filename passed
    }
    fseek(f, 0L, SEEK_END); // get the file size
    iInSize = (int)ftell(f);
    fseek(f, 0, SEEK_SET);
    pData = (uint8_t *)malloc(iInSize);
    fread(pData, 1, iInSize, f);
    fclose(f);
    
    rc = png.openRAM(pData, iInSize, NULL);
    if (rc != PNG_SUCCESS) {
        fprintf(stderr, "Error opening PNG file: %d\n", rc);
        return -1;
    }
    if (png.getBpp() != 1) {
        fprintf(stderr, "PNG image must be 1 bit per pixel!\n");
        return -1;
    }
//        printf("image specs: (%d x %d), %d bpp, pixel type: %d\n", png.getWidth(), png.getHeight(), png.getBpp(), png.getPixelType());
    png.setBuffer((uint8_t *)malloc(png.getBufferSize()));
    rc = png.decode(NULL, 0);
    if (rc != PNG_SUCCESS) {
        fprintf(stderr, "PNG decode returned error: %d\n", rc);
        return -1;
    }
    if (png.getPixelType() == PNG_PIXEL_INDEXED) {
        pPalette = png.getPalette();
        uint32_t u32Gray0, u32Gray1;
        u32Gray0 = pPalette[0] + (pPalette[1] << 2) + pPalette[2];
        u32Gray1 = pPalette[3] + (pPalette[4] << 2) + pPalette[5];
        if (u32Gray0 < u32Gray1) { // index 0 is the darker color; output needs 1 = black
          bInvert = 0; // don't invert
        }
    }
    if (bInvert) { // JBIG has inverted definition of white vs black compared to PNG
        uint8_t *s = png.getBuffer();
        int i, iCount;
        iCount = ((png.getWidth()+7)/8) * png.getHeight();
        for (i=0; i<iCount; i++) {
            s[i] = ~s[i];
        }
    }
    SaveJBIG(png.getBuffer(), png.getWidth(), png.getHeight());
    free(png.getBuffer());
    png.close();
    if (iOutSize && (iOutSize * 100)/iInSize < PERCENT_THRESHOLD) {
        f = fopen(argv[2], "wb");
        if (!f) {
            fprintf(stderr, "Error opening output file %s\n", argv[2]);
            return -1;
        }
        fwrite(pOutput, 1, iOutSize, f);
        fflush(f);
        fclose(f);
        return 1; // use the image
    }
    return 0;
} /* main() */
