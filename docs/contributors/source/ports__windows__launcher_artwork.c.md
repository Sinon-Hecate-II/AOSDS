# `ports/windows/launcher_artwork.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/windows/launcher_artwork.c) · 61 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static HBITMAP decode_image(BYTE *data,DWORD length,int *width,int *height)` | [6–38](../../../ports/windows/launcher_artwork.c#L6-L38) | `memcmp`, `FAILED`, `CoCreateInstance`, `IWICImagingFactory_CreateStream`, `IWICStream_InitializeFromMemory`, `IWICImagingFactory_CreateDecoder`, `IWICBitmapDecoder_Initialize`, `IWICBitmapDecoder_GetContainerFormat`, `IsEqualGUID`, `IWICBitmapDecoder_GetFrameCount`, `IWICBitmapDecoder_GetFrame`, `IWICBitmapFrameDecode_GetSize`, `IWICImagingFactory_CreateFormatConverter`, `IWICFormatConverter_Initialize`, `CreateDIBSection`, `IWICFormatConverter_CopyPixels`, `DeleteObject`, `IWICFormatConverter_Release` |
| `int launcher_artwork_load(LauncherArtwork *art)` | [41–56](../../../ports/windows/launcher_artwork.c#L41-L56) | `launcher_artwork_clear`, `GetModuleHandleW`, `FindResourceW`, `MAKEINTRESOURCEW`, `LoadResource`, `LockResource`, `SizeofResource`, `CoInitializeEx`, `FAILED`, `decode_image`, `SUCCEEDED`, `CoUninitialize` |
| `void launcher_artwork_clear(LauncherArtwork *art)` | [57–61](../../../ports/windows/launcher_artwork.c#L57-L61) | `DeleteObject` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

No conventional file-scope declaration matched.

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `decode_image` ([6–38](../../../ports/windows/launcher_artwork.c#L6-L38)): `IWICImagingFactory *factory` ([8](../../../ports/windows/launcher_artwork.c#L8)); `IWICStream *stream` ([9](../../../ports/windows/launcher_artwork.c#L9)); `IWICBitmapDecoder *decoder` ([10](../../../ports/windows/launcher_artwork.c#L10)); `IWICBitmapFrameDecode *frame` ([11](../../../ports/windows/launcher_artwork.c#L11)); `IWICFormatConverter *converter` ([12](../../../ports/windows/launcher_artwork.c#L12)); `HBITMAP bitmap` ([13](../../../ports/windows/launcher_artwork.c#L13)); `void *pixels` ([13](../../../ports/windows/launcher_artwork.c#L13)); `UINT w` ([14](../../../ports/windows/launcher_artwork.c#L14)); `GUID format` ([14](../../../ports/windows/launcher_artwork.c#L14)); `const GUID *codec` ([16](../../../ports/windows/launcher_artwork.c#L16)); `const BYTE png[]` ([17](../../../ports/windows/launcher_artwork.c#L17)); `BITMAPINFO info` ([27](../../../ports/windows/launcher_artwork.c#L27))
- `launcher_artwork_load` ([41–56](../../../ports/windows/launcher_artwork.c#L41-L56)): `HMODULE module` ([44](../../../ports/windows/launcher_artwork.c#L44)); `HRSRC resource` ([45](../../../ports/windows/launcher_artwork.c#L45)); `HGLOBAL loaded` ([47](../../../ports/windows/launcher_artwork.c#L47)); `BYTE *data` ([48](../../../ports/windows/launcher_artwork.c#L48)); `DWORD length` ([49](../../../ports/windows/launcher_artwork.c#L49)); `HRESULT hr` ([51](../../../ports/windows/launcher_artwork.c#L51))
