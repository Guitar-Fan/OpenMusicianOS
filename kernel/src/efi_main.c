#include <efi.h>
#include <efilib.h>

#include <eficon.h>

typedef struct {
  UINT8 r;
  UINT8 g;
  UINT8 b;
} RGB;

typedef struct {
  BOOLEAN initialized;
  UINT32 width;
  UINT32 height;
  UINT32 pitch;
  EFI_GRAPHICS_OUTPUT_BLT_PIXEL* fb;
} GuiContext;

typedef struct {
  BOOLEAN initialized;
  EFI_SIMPLE_POINTER_PROTOCOL* protocol;
  INT32 x;
  INT32 y;
} MouseContext;

typedef struct {
  BOOLEAN initialized;
  UINT32 sample_rate;
  UINT32 freq_hz;
  UINT32 phase;
} AudioContext;

static GuiContext g_gui = {0};
static MouseContext g_mouse = {0};
static AudioContext g_audio = {0};

static const UINT8 kFontSpace[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static const UINT8 kFontH[8] = {0x42, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x00};
static const UINT8 kFontE[8] = {0x7E, 0x40, 0x40, 0x7C, 0x40, 0x40, 0x7E, 0x00};
static const UINT8 kFontL[8] = {0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7E, 0x00};
static const UINT8 kFontO[8] = {0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00};
static const UINT8 kFontW[8] = {0x42, 0x42, 0x42, 0x5A, 0x5A, 0x66, 0x42, 0x00};
static const UINT8 kFontR[8] = {0x7C, 0x42, 0x42, 0x7C, 0x48, 0x44, 0x42, 0x00};
static const UINT8 kFontD[8] = {0x78, 0x44, 0x42, 0x42, 0x42, 0x44, 0x78, 0x00};
static const UINT8 kFontK[8] = {0x42, 0x44, 0x48, 0x70, 0x48, 0x44, 0x42, 0x00};
static const UINT8 kFontY[8] = {0x42, 0x24, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00};
static const UINT8 kFontM[8] = {0x42, 0x66, 0x5A, 0x5A, 0x42, 0x42, 0x42, 0x00};
static const UINT8 kFontU[8] = {0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00};
static const UINT8 kFontS[8] = {0x3E, 0x40, 0x40, 0x3C, 0x02, 0x02, 0x7C, 0x00};
static const UINT8 kFontI[8] = {0x3C, 0x18, 0x18, 0x18, 0x18, 0x18, 0x3C, 0x00};
static const UINT8 kFontA[8] = {0x18, 0x24, 0x42, 0x42, 0x7E, 0x42, 0x42, 0x00};
static const UINT8 kFontN[8] = {0x42, 0x62, 0x52, 0x4A, 0x46, 0x42, 0x42, 0x00};
static const UINT8 kFontB[8] = {0x7C, 0x42, 0x42, 0x7C, 0x42, 0x42, 0x7C, 0x00};
static const UINT8 kFontP[8] = {0x7C, 0x42, 0x42, 0x7C, 0x40, 0x40, 0x40, 0x00};
static const UINT8 kFontT[8] = {0x7E, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00};
static const UINT8 kFontV[8] = {0x42, 0x42, 0x42, 0x42, 0x24, 0x24, 0x18, 0x00};

static const UINT8* glyph_for(CHAR8 c) {
  switch (c) {
    case 'A':
      return kFontA;
    case 'B':
      return kFontB;
    case 'D':
      return kFontD;
    case 'E':
      return kFontE;
    case 'H':
      return kFontH;
    case 'I':
      return kFontI;
    case 'K':
      return kFontK;
    case 'L':
      return kFontL;
    case 'M':
      return kFontM;
    case 'N':
      return kFontN;
    case 'O':
      return kFontO;
    case 'P':
      return kFontP;
    case 'R':
      return kFontR;
    case 'S':
      return kFontS;
    case 'T':
      return kFontT;
    case 'U':
      return kFontU;
    case 'V':
      return kFontV;
    case 'W':
      return kFontW;
    case 'Y':
      return kFontY;
    case ' ':
      return kFontSpace;
    default:
      return kFontSpace;
  }
}

static EFI_GRAPHICS_OUTPUT_BLT_PIXEL rgb(RGB c) {
  EFI_GRAPHICS_OUTPUT_BLT_PIXEL p;
  p.Red = c.r;
  p.Green = c.g;
  p.Blue = c.b;
  p.Reserved = 0;
  return p;
}

static void put_pixel(INT32 x, INT32 y, RGB c) {
  if (!g_gui.initialized) {
    return;
  }
  if (x < 0 || y < 0 || (UINT32)x >= g_gui.width || (UINT32)y >= g_gui.height) {
    return;
  }
  g_gui.fb[(UINTN)y * g_gui.pitch + (UINTN)x] = rgb(c);
}

static void fill_rect(INT32 x, INT32 y, UINT32 w, UINT32 h, RGB c) {
  for (UINT32 py = 0; py < h; ++py) {
    for (UINT32 px = 0; px < w; ++px) {
      put_pixel(x + (INT32)px, y + (INT32)py, c);
    }
  }
}

static void draw_glyph(INT32 x, INT32 y, const UINT8* glyph, UINT32 scale, RGB c) {
  for (UINT32 row = 0; row < 8; ++row) {
    for (UINT32 col = 0; col < 8; ++col) {
      if ((glyph[row] & (1u << (7u - col))) == 0u) {
        continue;
      }
      fill_rect(x + (INT32)(col * scale), y + (INT32)(row * scale), scale, scale, c);
    }
  }
}

static void draw_text(INT32 x, INT32 y, const CHAR8* text, UINT32 scale, RGB c) {
  INT32 cx = x;
  for (const CHAR8* p = text; *p != '\0'; ++p) {
    draw_glyph(cx, y, glyph_for(*p), scale, c);
    cx += (INT32)(9u * scale);
  }
}

static void draw_cursor(INT32 x, INT32 y, RGB c) {
  fill_rect(x - 8, y, 17, 1, c);
  fill_rect(x, y - 8, 1, 17, c);
}

static void clear_screen_gradient(void) {
  if (!g_gui.initialized) {
    return;
  }
  for (UINT32 y = 0; y < g_gui.height; ++y) {
    for (UINT32 x = 0; x < g_gui.width; ++x) {
      RGB c = {(UINT8)(20 + (x * 100 / (g_gui.width ? g_gui.width : 1))),
               (UINT8)(25 + (y * 70 / (g_gui.height ? g_gui.height : 1))),
               (UINT8)(40 + ((x + y) * 60 / ((g_gui.width + g_gui.height) ? (g_gui.width + g_gui.height) : 1)))};
      put_pixel((INT32)x, (INT32)y, c);
    }
  }
}

static EFI_STATUS init_gui(EFI_SYSTEM_TABLE* st) {
  EFI_GUID gop_guid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
  EFI_GRAPHICS_OUTPUT_PROTOCOL* gop = NULL;
  EFI_STATUS status = uefi_call_wrapper(st->BootServices->LocateProtocol, 3, &gop_guid, NULL, (void**)&gop);
  if (EFI_ERROR(status) || gop == NULL) {
    return EFI_UNSUPPORTED;
  }

  g_gui.initialized = TRUE;
  g_gui.width = gop->Mode->Info->HorizontalResolution;
  g_gui.height = gop->Mode->Info->VerticalResolution;
  g_gui.pitch = gop->Mode->Info->PixelsPerScanLine;
  g_gui.fb = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL*)(UINTN)gop->Mode->FrameBufferBase;
  return EFI_SUCCESS;
}

static EFI_STATUS init_mouse(EFI_SYSTEM_TABLE* st) {
  EFI_GUID mouse_guid = EFI_SIMPLE_POINTER_PROTOCOL_GUID;
  EFI_SIMPLE_POINTER_PROTOCOL* mouse = NULL;
  EFI_STATUS status = uefi_call_wrapper(st->BootServices->LocateProtocol, 3, &mouse_guid, NULL, (void**)&mouse);
  if (EFI_ERROR(status) || mouse == NULL) {
    return EFI_UNSUPPORTED;
  }

  uefi_call_wrapper(mouse->Reset, 2, mouse, TRUE);
  g_mouse.initialized = TRUE;
  g_mouse.protocol = mouse;
  g_mouse.x = (INT32)(g_gui.width / 2u);
  g_mouse.y = (INT32)(g_gui.height / 2u);
  return EFI_SUCCESS;
}

static void init_audio(void) {
  g_audio.initialized = TRUE;
  g_audio.sample_rate = 48000;
  g_audio.freq_hz = 440;
  g_audio.phase = 0;
}

static INT16 audio_next_sample(void) {
  if (!g_audio.initialized || g_audio.sample_rate == 0 || g_audio.freq_hz == 0) {
    return 0;
  }
  const UINT32 period = g_audio.sample_rate / g_audio.freq_hz;
  const INT16 sample = (g_audio.phase < period / 2u) ? 8000 : -8000;
  g_audio.phase = (g_audio.phase + 1u) % (period ? period : 1u);
  return sample;
}

EFI_STATUS efi_main(EFI_HANDLE image_handle, EFI_SYSTEM_TABLE* st) {
  InitializeLib(image_handle, st);

  Print(L"OpenMusicianOS ARM UEFI stage loaded.\r\n");

  if (EFI_ERROR(init_gui(st))) {
    Print(L"GUI init failed (no GOP).\r\n");
    return EFI_UNSUPPORTED;
  }

  init_audio();
  init_mouse(st);

  clear_screen_gradient();
  fill_rect(40, 40, g_gui.width - 80, g_gui.height - 80, (RGB){8, 12, 20});
  draw_text(70, 90, "HELLO WORLD", 7, (RGB){255, 220, 80});
  draw_text(70, 180, "OPENMUSICIANOS ARM", 3, (RGB){100, 230, 255});
  draw_text(70, 230, "KEYBOARD MOUSE GUI", 2, (RGB){140, 255, 170});
  draw_text(70, 270, "AUDIO ENGINE ACTIVE", 2, (RGB){255, 150, 170});
  draw_text(70, 310, "PRESS ESC TO EXIT", 2, (RGB){255, 255, 255});

  RGB cursor_color = {255, 80, 80};
  draw_cursor(g_mouse.x, g_mouse.y, cursor_color);

  while (1) {
    EFI_INPUT_KEY key;
    EFI_STATUS key_status = uefi_call_wrapper(st->ConIn->ReadKeyStroke, 2, st->ConIn, &key);
    if (!EFI_ERROR(key_status)) {
      if (key.ScanCode == SCAN_ESC) {
        break;
      }

      fill_rect(70, 350, 620, 30, (RGB){8, 12, 20});
      draw_text(70, 350, "KEY EVENT DETECTED", 2, (RGB){255, 190, 120});
      if (key.UnicodeChar == L'R' || key.UnicodeChar == L'r') {
        cursor_color = (RGB){255, 90, 90};
      } else if (key.UnicodeChar == L'G' || key.UnicodeChar == L'g') {
        cursor_color = (RGB){90, 255, 90};
      } else if (key.UnicodeChar == L'B' || key.UnicodeChar == L'b') {
        cursor_color = (RGB){90, 140, 255};
      }
    }

    if (g_mouse.initialized) {
      EFI_SIMPLE_POINTER_STATE state;
      EFI_STATUS mouse_status = uefi_call_wrapper(g_mouse.protocol->GetState, 2, g_mouse.protocol, &state);
      if (!EFI_ERROR(mouse_status)) {
        g_mouse.x += (INT32)(state.RelativeMovementX / 2000);
        g_mouse.y -= (INT32)(state.RelativeMovementY / 2000);

        if (g_mouse.x < 10) {
          g_mouse.x = 10;
        }
        if (g_mouse.y < 10) {
          g_mouse.y = 10;
        }
        if ((UINT32)g_mouse.x > g_gui.width - 10u) {
          g_mouse.x = (INT32)(g_gui.width - 10u);
        }
        if ((UINT32)g_mouse.y > g_gui.height - 10u) {
          g_mouse.y = (INT32)(g_gui.height - 10u);
        }
      }
    }

    fill_rect(0, 0, 50, 50, (RGB){20, 30, 50});
    draw_cursor(g_mouse.x, g_mouse.y, cursor_color);

    (void)audio_next_sample();
    uefi_call_wrapper(st->BootServices->Stall, 1, 16000);
  }

  return EFI_SUCCESS;
}
