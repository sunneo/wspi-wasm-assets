/* 建置用最小墊片（非 Wine 原檔）：winemine 只用到除錯巨集，mingw 沒有 wine/debug.h */
#define WINE_DEFAULT_DEBUG_CHANNEL(x)
#define WINE_TRACE(...) ((void)0)
#define WINE_WARN(...) ((void)0)
#define WINE_ERR(...) ((void)0)
#define WINE_FIXME(...) ((void)0)
#define WINE_MESSAGE(...) ((void)0)
#define ARRAY_SIZE(a) (sizeof(a)/sizeof((a)[0]))
#define GetDpiForWindow(w) 96
#define RtlUshortByteSwap(v) __builtin_bswap16(v)
