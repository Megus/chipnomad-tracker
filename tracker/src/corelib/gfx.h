#ifndef __GFX_H__
#define __GFX_H__

#include <stdint.h>

// Font resolution entry
struct FontResolution {
  int charWidth; // Character width in pixels
  int charHeight; // Character height in pixels
  const uint8_t* data; // Font bitmap data (95 chars, ASCII 32-126)
};

// Font with multiple resolutions
struct Font {
  char name[16];
  FontResolution resolutions[5];  // Up to 5 resolutions. Need to be ordered from the smallest to the largest.
  int resolutionCount;
};

// ChipNomad color theme. RGB colors
struct ColorTheme {
  int background;
  int textEmpty;
  int textInfo;
  int textDefault;
  int textValue;
  int textTitles;
  int playMarkers;
  int cursor;
  int selection;
  int warning;
};

// Bitmap structure for grayscale images
struct Bitmap {
  int widthChars;      // Width in characters
  int heightChars;     // Height in characters
  int widthPixels;     // Actual pixel width (widthChars * charWidth)
  int heightPixels;    // Actual pixel height (heightChars * charHeight)
  uint8_t* data;       // Grayscale data (0=background, 255=foreground), row-major
  void* userdata;      // Platform-specific data (e.g., SDL_Texture*)
};

struct Rect {
  int x;
  int y;
  int w;
  int h;
};

// Graphics functions
class Gfx {
  public:
    Gfx();
    virtual ~Gfx();

    virtual int setup(int* screenWidth, int* screenHeight) = 0;
    virtual void teardown() = 0;

    // Colors
    virtual void setFgColor(int rgb) = 0;
    virtual void setCursorColor(int rgb) = 0;
    virtual void setBgColor(int rgb) = 0;

    // Screen
    virtual void clear() = 0;
    virtual void updateScreen() = 0;

    // Character-grid drawing (coordinates in characters on a 40x20 grid)
    virtual void clearRect(int x, int y, int w, int h) = 0;
    void clearRect(const Rect& r) { clearRect(r.x, r.y, r.w, r.h); };
    virtual void cursor(int x, int y, int w) = 0;
    virtual void rect(int x, int y, int w, int h) = 0;
    void rect(const Rect& r) { rect(r.x, r.y, r.w, r.h); };
    virtual void print(int x, int y, const char* text) = 0;
    virtual void printf(int x, int y, const char* format, ...) = 0;

    // Bitmaps
    virtual Bitmap* bitmapCreate(int widthChars, int heightChars) = 0;
    virtual void bitmapClear(Bitmap* bitmap) = 0;
    virtual void bitmapFree(Bitmap* bitmap) = 0;
    virtual void drawBitmap(Bitmap* bitmap, int x, int y) = 0;

    // Font
    Font* loadFont(const char* path); // Load a font from a .cnfont file. Returns NULL on error.
    void setFont(const Font* font); // Set the current font (NULL resets to default)

    virtual int getCharWidth() = 0;
    virtual int getCharHeight() = 0;

    // HUD / virtual gamepad
    virtual void drawHUD() = 0;
    virtual void setButtonPressed(int buttonIndex, int pressed) = 0;

    ColorTheme theme;

  protected:
    const Font* font = nullptr;
    const FontResolution* selectFontResolution(int screenWidth, int screenHeight);
    void freeFont(const Font* font); // Free a loaded font (no-op for NULL or the default font).

    virtual void prepareFont() = 0;
};

#endif // __GFX_H__
