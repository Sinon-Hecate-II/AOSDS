# `ports/windows/launcher.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/windows/launcher.c) · 1395 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int is_file(const wchar_t *path)` | [65–69](../../../ports/windows/launcher.c#L65-L69) | `GetFileAttributesW` |
| `static int can_launch(void)` | [71–75](../../../ports/windows/launcher.c#L71-L75) | `is_file`, `port_windows_has_prepared_assets`, `port_windows_has_assets` |
| `static int clamp(int value,int low,int high)` | [77–82](../../../ports/windows/launcher.c#L77-L82) | — |
| `static void reset_setup_progress(void)` | [84–89](../../../ports/windows/launcher.c#L84-L89) | `setup_progress_reset`, `wcscpy` |
| `static int configure_setup_log_path(void)` | [91–103](../../../ports/windows/launcher.c#L91-L103) | `swprintf`, `DeleteFileW`, `GetLastError` |
| `static void poll_setup_progress(HWND window)` | [105–129](../../../ports/windows/launcher.c#L105-L129) | `CreateFileW`, `GetFileSizeEx`, `CloseHandle`, `setup_progress_reset`, `SetFilePointerEx`, `ReadFile`, `setup_progress_feed`, `MultiByteToWideChar`, `wcscpy`, `InvalidateRect` |
| `static void fill(HDC dc,RECT rect,COLORREF colour)` | [131–136](../../../ports/windows/launcher.c#L131-L136) | `CreateSolidBrush`, `FillRect`, `DeleteObject` |
| `static void label(HDC dc,HFONT font,COLORREF colour,int x,int y,const wchar_t *value)` | [138–145](../../../ports/windows/launcher.c#L138-L145) | `SelectObject`, `SetTextColor`, `SetBkMode`, `TextOutW`, `wcslen` |
| `static RECT preview_rect(ScreenRect rect)` | [147–151](../../../ports/windows/launcher.c#L147-L151) | — |
| `static void paint_screen(HDC dc,ScreenRect screen,int is_bottom)` | [153–169](../../../ports/windows/launcher.c#L153-L169) | `preview_rect`, `RGB`, `fill`, `InflateRect`, `label`, `swprintf` |
| `static void panel(HDC dc,RECT r,COLORREF colour,COLORREF outline,int radius)` | [171–177](../../../ports/windows/launcher.c#L171-L177) | `CreateSolidBrush`, `CreatePen`, `SelectObject`, `RoundRect`, `DeleteObject` |
| `static void text_rect(HDC dc,HFONT font,COLORREF colour,RECT r,const wchar_t *value,UINT flags)` | [178–182](../../../ports/windows/launcher.c#L178-L182) | `SelectObject`, `SetTextColor`, `SetBkMode`, `DrawTextW` |
| `static void line(HDC dc,int x,int y,int xx,int yy,COLORREF colour)` | [183–187](../../../ports/windows/launcher.c#L183-L187) | `CreatePen`, `SelectObject`, `MoveToEx`, `LineTo`, `DeleteObject` |
| `static void progress_bar(HDC dc,RECT outer,int percent,const wchar_t *phase)` | [189–204](../../../ports/windows/launcher.c#L189-L204) | `clamp`, `panel`, `RGB`, `InflateRect`, `fill`, `swprintf`, `label`, `text_rect` |
| `static void gradient(HDC dc,RECT r,COLORREF top,COLORREF bottom)` | [205–211](../../../ports/windows/launcher.c#L205-L211) | `GetRValue`, `GetGValue`, `GetBValue`, `GradientFill`, `fill` |
| `static int draw_art(HDC dc,RECT r,const LauncherArtwork *art)` | [212–225](../../../ports/windows/launcher.c#L212-L225) | `CreateCompatibleDC`, `SelectObject`, `AlphaBlend`, `DeleteDC` |
| `static void paint_artwork(HDC dc,RECT r)` | [226–239](../../../ports/windows/launcher.c#L226-L239) | `SaveDC`, `IntersectClipRect`, `gradient`, `RGB`, `line`, `draw_art`, `text_rect`, `label`, `RestoreDC` |
| `static void paint_sidebar(HDC dc)` | [240–247](../../../ports/windows/launcher.c#L240-L247) | `gradient`, `RGB`, `line`, `text_rect`, `label` |
| `static void paint_home(HDC dc)` | [248–274](../../../ports/windows/launcher.c#L248-L274) | `paint_artwork`, `panel`, `label`, `can_launch`, `text_rect`, `MultiByteToWideChar`, `RGB`, `progress_bar` |
| `static void paint(HWND window)` | [275–343](../../../ports/windows/launcher.c#L275-L343) | `BeginPaint`, `CreateCompatibleDC`, `CreateCompatibleBitmap`, `SelectObject`, `SaveDC`, `SetMapMode`, `SetWindowExtEx`, `SetViewportExtEx`, `gradient`, `RGB`, `paint_sidebar`, `paint_home`, `SetWindowOrgEx`, `label`, `panel`, `text_rect`, `MultiByteToWideChar`, `fill` |
| `static int control_page(int id)` | [344–348](../../../ports/windows/launcher.c#L344-L348) | `launcher_control_spec` |
| `static int key_from_message(LPARAM lp)` | [360–364](../../../ports/windows/launcher.c#L360-L364) | — |
| `static void key_caption(int key,wchar_t out[80])` | [365–370](../../../ports/windows/launcher.c#L365-L370) | `GetKeyNameTextW`, `swprintf` |
| `static void refresh_bindings(void)` | [371–379](../../../ports/windows/launcher.c#L371-L379) | `key_caption`, `SetWindowTextW`, `MultiByteToWideChar`, `input_pad_name` |
| `static void finish_binding(HWND window,int value)` | [380–385](../../../ports/windows/launcher.c#L380-L385) | `input_rebind`, `refresh_bindings`, `InvalidateRect` |
| `static void poll_bindings(HWND window)` | [386–400](../../../ports/windows/launcher.c#L386-L400) | `controller_poll`, `controller_name`, `MultiByteToWideChar`, `swprintf`, `wcscpy`, `controller_count`, `wcscmp`, `InvalidateRect`, `GetForegroundWindow`, `UINT32_C`, `finish_binding` |
| `static void show_page(HWND window,int next)` | [401–419](../../../ports/windows/launcher.c#L401-L419) | `KillTimer`, `controller_close`, `controller_open`, `refresh_bindings`, `poll_bindings`, `SetTimer`, `ShowWindow`, `control_page`, `IsWindowEnabled`, `SetFocus`, `SendMessageW`, `InvalidateRect` |
| `static void back_page(HWND window)` | [420–423](../../../ports/windows/launcher.c#L420-L423) | `show_page` |
| `static void find_checkout(wchar_t folder[MAX_PATH])` | [424–438](../../../ports/windows/launcher.c#L424-L438) | `wcslen`, `swprintf`, `is_file`, `wcscpy`, `wcsrchr` |
| `static int has_prebuilt_game(void)` | [441–447](../../../ports/windows/launcher.c#L441-L447) | `_wcsicmp`, `swprintf`, `is_file` |
| `static void refresh_game_paths(void)` | [449–469](../../../ports/windows/launcher.c#L449-L469) | `swprintf`, `wcscpy`, `has_prebuilt_game`, `is_file`, `port_windows_find_assets` |
| `static void init_paths(void)` | [471–485](../../../ports/windows/launcher.c#L471-L485) | `port_windows_module_folder`, `wcslen`, `wcscpy`, `FindResourceW`, `MAKEINTRESOURCEW`, `find_checkout`, `refresh_game_paths`, `GetEnvironmentVariableW`, `wcscat`, `CreateDirectoryW`, `swprintf` |
| `static int save_options(HWND window)` | [487–513](../../../ports/windows/launcher.c#L487-L513) | `screen_layout_format`, `MultiByteToWideChar`, `WritePrivateProfileStringW`, `MessageBoxW`, `input_format` |
| `static int game_idle(HWND window)` | [515–534](../../../ports/windows/launcher.c#L515-L534) | `MessageBoxW`, `WaitForSingleObject`, `CloseHandle`, `KillTimer` |
| `static HANDLE start_game_process(HWND window,wchar_t *command,ScreenLayout layout,int retail,const wchar_t *log_name)` | [536–582](../../../ports/windows/launcher.c#L536-L582) | `screen_layout_format`, `input_format`, `SetEnvironmentVariableA`, `MessageBoxW`, `swprintf`, `CreateFileW`, `CreateProcessW`, `CloseHandle` |
| `static void launch_game(HWND window)` | [584–597](../../../ports/windows/launcher.c#L584-L597) | `game_idle`, `refresh_game_paths`, `can_launch`, `prepare_rom`, `swprintf`, `start_game_process`, `SetTimer`, `setup_controls` |
| `static void update_option_buttons(void)` | [599–604](../../../ports/windows/launcher.c#L599-L604) | `SetWindowTextW` |
| `static int same_save_file(const wchar_t *source,const wchar_t *destination)` | [608–619](../../../ports/windows/launcher.c#L608-L619) | `CreateFileW`, `GetFileInformationByHandle`, `CloseHandle` |
| `static int import_destination_path(wchar_t path[MAX_PATH],int retail)` | [623–641](../../../ports/windows/launcher.c#L623-L641) | `GetEnvironmentVariableW`, `wcscpy`, `swprintf`, `GetFullPathNameW` |
| `static ImportDestination import_destination_state(const wchar_t *path)` | [642–649](../../../ports/windows/launcher.c#L642-L649) | `GetFileAttributesW`, `GetLastError` |
| `static void show_import_error(HWND window,DWORD status,const wchar_t *destination)` | [651–667](../../../ports/windows/launcher.c#L651-L667) | `swprintf`, `CreateFileW`, `ReadFile`, `MultiByteToWideChar`, `CloseHandle`, `MessageBoxW` |
| `static void import_game_save(HWND window)` | [669–746](../../../ports/windows/launcher.c#L669-L746) | `game_idle`, `refresh_game_paths`, `is_file`, `MessageBoxW`, `GetOpenFileNameW`, `import_destination_path`, `import_destination_state`, `import_action`, `same_save_file`, `swprintf`, `import_question`, `GetTempFileNameW`, `CopyFileW`, `DeleteFileW`, `GetFileAttributesW`, `SetFileAttributesW`, `wcsrchr`, `start_game_process` |
| `static void setup_controls(HWND window)` | [748–772](../../../ports/windows/launcher.c#L748-L772) | `EnableWindow`, `SetWindowTextW`, `can_launch`, `GetParent`, `GetFocus`, `IsWindowEnabled`, `SetFocus`, `InvalidateRect` |
| `static int safe_update_path(const wchar_t *path)` | [777–781](../../../ports/windows/launcher.c#L777-L781) | `GetFileAttributesW` |
| `static int init_updates(void)` | [783–808](../../../ports/windows/launcher.c#L783-L808) | `wcslen`, `GetModuleFileNameW`, `wcsrchr`, `_wcsicmp`, `swprintf`, `is_file`, `safe_update_path`, `CreateFileW`, `GetPrivateProfileStringW`, `wcstoll`, `wcscpy`, `DeleteFileW`, `RemoveDirectoryW` |
| `static int stage_update_worker(void)` | [810–825](../../../ports/windows/launcher.c#L810-L825) | `safe_update_path`, `CreateDirectoryW`, `GetLastError`, `is_file`, `LoadResource`, `LockResource`, `SizeofResource`, `CreateFileW`, `WriteFile`, `CloseHandle`, `DeleteFileW` |
| `static HANDLE start_update_worker(int apply)` | [827–838](../../../ports/windows/launcher.c#L827-L838) | `swprintf`, `GetCurrentProcessId`, `CreateProcessW`, `CloseHandle` |
| `static void handoff_update(HWND window)` | [840–852](../../../ports/windows/launcher.c#L840-L852) | `stage_update_worker`, `start_update_worker`, `CloseHandle`, `DestroyWindow`, `wcscpy`, `setup_controls`, `MessageBoxW` |
| `static void check_updates(HWND window,int manual)` | [854–907](../../../ports/windows/launcher.c#L854-L907) | `MessageBoxW`, `swprintf`, `is_file`, `setup_controls`, `handoff_update`, `DeleteFileW`, `RemoveDirectoryW`, `screen_layout_format`, `strcmp`, `input_equal`, `time`, `awds_update_due`, `stage_update_worker`, `wcscpy`, `InvalidateRect`, `WritePrivateProfileStringW`, `SetTimer`, `start_update_worker` |
| `static void poll_update(HWND window)` | [909–926](../../../ports/windows/launcher.c#L909-L926) | `WaitForSingleObject`, `GetExitCodeProcess`, `CloseHandle`, `KillTimer`, `wcscpy`, `setup_controls`, `handoff_update`, `DeleteFileW`, `RemoveDirectoryW`, `MessageBoxW` |
| `static void remove_worker_file(void)` | [928–934](../../../ports/windows/launcher.c#L928-L934) | `DeleteFileW` |
| `static int stage_worker(void)` | [936–961](../../../ports/windows/launcher.c#L936-L961) | `LoadResource`, `LockResource`, `SizeofResource`, `GetTempPathW`, `GetTempFileNameW`, `swprintf`, `MoveFileW`, `DeleteFileW`, `CreateFileW`, `WriteFile`, `CloseHandle`, `remove_worker_file` |
| `static void prepare_rom(HWND window)` | [963–1033](../../../ports/windows/launcher.c#L963-L1033) | `game_idle`, `is_file`, `MessageBoxW`, `SearchPathW`, `GetOpenFileNameW`, `reset_setup_progress`, `configure_setup_log_path`, `stage_worker`, `swprintf`, `has_prebuilt_game`, `SetTimer`, `remove_worker_file`, `CreateProcessW`, `KillTimer`, `CloseHandle`, `setup_controls`, `InvalidateRect` |
| `static void poll_setup(HWND window)` | [1036–1060](../../../ports/windows/launcher.c#L1036-L1060) | `poll_setup_progress`, `WaitForSingleObject`, `GetExitCodeProcess`, `CloseHandle`, `remove_worker_file`, `KillTimer`, `refresh_game_paths`, `setup_controls`, `can_launch`, `show_page`, `launch_game`, `MessageBoxW`, `InvalidateRect` |
| `static void start_drag(HWND window,int x,int y)` | [1062–1079](../../../ports/windows/launcher.c#L1062-L1079) | `preview_rect`, `PtInRect`, `SetCapture`, `InvalidateRect` |
| `static void resize_screen(ScreenRect *rect,int scale)` | [1081–1088](../../../ports/windows/launcher.c#L1081-L1088) | `clamp` |
| `static void update_drag(HWND window,int x,int y)` | [1090–1103](../../../ports/windows/launcher.c#L1090-L1103) | `resize_screen`, `clamp`, `InvalidateRect` |
| `static int edit_key(HWND window,WPARAM key)` | [1105–1122](../../../ports/windows/launcher.c#L1105-L1122) | `GetKeyState`, `resize_screen`, `clamp`, `InvalidateRect` |
| `static int create_control(HWND window,const LauncherControlSpec *spec)` | [1133–1155](../../../ports/windows/launcher.c#L1133-L1155) | `launcher_ui_px`, `CreateWindowExW`, `GetModuleHandleW`, `SendMessageW`, `launcher_history_text`, `MAKELPARAM`, `SetWindowTextW`, `GetWindowTextLengthW`, `free`, `SetWindowSubclass` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `static const COLORREF background` | [26](../../../ports/windows/launcher.c#L26) | `static const COLORREF background=RGB(39,65,105), card=RGB(24,37,58), edge=RGB(81,105,145);` |
| `static const COLORREF ink` | [27](../../../ports/windows/launcher.c#L27) | `static const COLORREF ink=RGB(245,248,255), muted=RGB(190,207,229), accent=RGB(48,145,241);` |
| `static const COLORREF sidebar` | [28](../../../ports/windows/launcher.c#L28) | `static const COLORREF sidebar=RGB(24,37,58);` |
| `static HWND controls[CONTROL_END-LAUNCH]` | [29](../../../ports/windows/launcher.c#L29) | `static HWND controls[CONTROL_END-LAUNCH];` |
| `static int single_screen` | [30](../../../ports/windows/launcher.c#L30) | `static int single_screen, retail_format=1, draft_single, draft_retail;` |
| `static int free_transport` | [31](../../../ports/windows/launcher.c#L31) | `static int free_transport, draft_free_transport;` |
| `static InputBindings saved_input` | [32](../../../ports/windows/launcher.c#L32) | `static InputBindings saved_input,draft_input;` |
| `static int capture_id` | [33](../../../ports/windows/launcher.c#L33) | `static int capture_id, capture_neutral, controller_available;` |
| `static HANDLE running_game` | [35](../../../ports/windows/launcher.c#L35) | `static HANDLE running_game, running_setup, running_update;` |
| `static SetupProgress setup_tracker` | [36](../../../ports/windows/launcher.c#L36) | `static SetupProgress setup_tracker;` |
| `static LONGLONG setup_log_offset` | [37](../../../ports/windows/launcher.c#L37) | `static LONGLONG setup_log_offset;` |
| `static int setup_failed` | [38](../../../ports/windows/launcher.c#L38) | `static int setup_failed;` |
| `static HANDLE install_lock` | [41](../../../ports/windows/launcher.c#L41) | `static HANDLE install_lock=INVALID_HANDLE_VALUE;` |
| `static int update_enabled` | [42](../../../ports/windows/launcher.c#L42) | `static int update_enabled, update_pending, manual_update;` |
| `static HFONT regular` | [46](../../../ports/windows/launcher.c#L46) | `static HFONT regular, heading, small, title_font, button_font, edit_font, play_font, icon_font;` |
| `static int ui_scale` | [47](../../../ports/windows/launcher.c#L47) | `static int ui_scale=100, client_width=CLIENT_WIDTH, client_height=CLIENT_HEIGHT;` |
| `static HBRUSH edit_brush` | [48](../../../ports/windows/launcher.c#L48) | `static HBRUSH edit_brush;` |
| `static LauncherArtwork logo_artwork` | [49](../../../ports/windows/launcher.c#L49) | `static LauncherArtwork logo_artwork;` |
| `static int page` | [50](../../../ports/windows/launcher.c#L50) | `static int page;` |
| `static HWND hovered` | [51](../../../ports/windows/launcher.c#L51) | `static HWND hovered;` |
| `static ScreenLayout saved` | [52](../../../ports/windows/launcher.c#L52) | `static ScreenLayout saved, draft;` |
| `static int editing` | [53](../../../ports/windows/launcher.c#L53) | `static int editing, selected=1, dragging, resizing;` |
| `static POINT origin` | [54](../../../ports/windows/launcher.c#L54) | `static POINT origin;` |
| `static ScreenRect initial` | [55](../../../ports/windows/launcher.c#L55) | `static ScreenRect initial;` |
| `static HRSRC worker_resource` | [58](../../../ports/windows/launcher.c#L58) | `static HRSRC worker_resource;` |
| `static const KeyScan key_scans[]` | [352](../../../ports/windows/launcher.c#L352) | `static const KeyScan key_scans[]={` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `is_file` ([65–69](../../../ports/windows/launcher.c#L65-L69)): `DWORD attributes` ([67](../../../ports/windows/launcher.c#L67))
- `configure_setup_log_path` ([91–103](../../../ports/windows/launcher.c#L91-L103)): `int n` ([93](../../../ports/windows/launcher.c#L93)); `DWORD error` ([99](../../../ports/windows/launcher.c#L99))
- `poll_setup_progress` ([105–129](../../../ports/windows/launcher.c#L105-L129)): `HANDLE file` ([110](../../../ports/windows/launcher.c#L110)); `LARGE_INTEGER size` ([113](../../../ports/windows/launcher.c#L113)); `char bytes[4096]` ([117](../../../ports/windows/launcher.c#L117)); `DWORD got` ([117](../../../ports/windows/launcher.c#L117)); `int changed` ([117](../../../ports/windows/launcher.c#L117))
- `fill` ([131–136](../../../ports/windows/launcher.c#L131-L136)): `HBRUSH brush` ([133](../../../ports/windows/launcher.c#L133))
- `label` ([138–145](../../../ports/windows/launcher.c#L138-L145)): `HGDIOBJ previous` ([140](../../../ports/windows/launcher.c#L140))
- `paint_screen` ([153–169](../../../ports/windows/launcher.c#L153-L169)): `RECT rect` ([155](../../../ports/windows/launcher.c#L155)); `COLORREF border` ([156](../../../ports/windows/launcher.c#L156)); `RECT inside` ([158](../../../ports/windows/launcher.c#L158))
- `panel` ([171–177](../../../ports/windows/launcher.c#L171-L177)): `HBRUSH b` ([173](../../../ports/windows/launcher.c#L173)); `HPEN p` ([173](../../../ports/windows/launcher.c#L173)); `HGDIOBJ ob` ([174](../../../ports/windows/launcher.c#L174))
- `text_rect` ([178–182](../../../ports/windows/launcher.c#L178-L182)): `HGDIOBJ old` ([180](../../../ports/windows/launcher.c#L180))
- `line` ([183–187](../../../ports/windows/launcher.c#L183-L187)): `HPEN p` ([185](../../../ports/windows/launcher.c#L185)); `HGDIOBJ old` ([185](../../../ports/windows/launcher.c#L185))
- `progress_bar` ([189–204](../../../ports/windows/launcher.c#L189-L204)): `int bounded` ([191](../../../ports/windows/launcher.c#L191)); `RECT inner` ([193](../../../ports/windows/launcher.c#L193)); `RECT fill_rect` ([196](../../../ports/windows/launcher.c#L196))
- `gradient` ([205–211](../../../ports/windows/launcher.c#L205-L211)): `TRIVERTEX v[2]` ([207](../../../ports/windows/launcher.c#L207)); `GRADIENT_RECT g` ([209](../../../ports/windows/launcher.c#L209))
- `draw_art` ([212–225](../../../ports/windows/launcher.c#L212-L225)): `HDC image` ([215](../../../ports/windows/launcher.c#L215)); `HGDIOBJ old` ([216](../../../ports/windows/launcher.c#L216)); `int sw` ([217](../../../ports/windows/launcher.c#L217)); `int dw` ([218](../../../ports/windows/launcher.c#L218)); `int x` ([221](../../../ports/windows/launcher.c#L221)); `BLENDFUNCTION blend` ([222](../../../ports/windows/launcher.c#L222)); `BOOL ok` ([223](../../../ports/windows/launcher.c#L223))
- `paint_artwork` ([226–239](../../../ports/windows/launcher.c#L226-L239)): `int state` ([228](../../../ports/windows/launcher.c#L228)); `RECT logo` ([233](../../../ports/windows/launcher.c#L233))
- `paint_home` ([248–274](../../../ports/windows/launcher.c#L248-L274)): `int ready` ([256](../../../ports/windows/launcher.c#L256))
- `paint` ([275–343](../../../ports/windows/launcher.c#L275-L343)): `PAINTSTRUCT ps` ([277](../../../ports/windows/launcher.c#L277)); `HDC output` ([277](../../../ports/windows/launcher.c#L277)); `HDC buffer` ([278](../../../ports/windows/launcher.c#L278)); `HBITMAP bitmap` ([278](../../../ports/windows/launcher.c#L278)); `HDC dc` ([279](../../../ports/windows/launcher.c#L279)); `HGDIOBJ previous` ([279](../../../ports/windows/launcher.c#L279)); `int direct_state` ([280](../../../ports/windows/launcher.c#L280)); `int content_state` ([286](../../../ports/windows/launcher.c#L286))
- `control_page` ([344–348](../../../ports/windows/launcher.c#L344-L348)): `const LauncherControlSpec *spec` ([346](../../../ports/windows/launcher.c#L346))
- `key_from_message` ([360–364](../../../ports/windows/launcher.c#L360-L364)): `unsigned scan` ([361](../../../ports/windows/launcher.c#L361))
- `finish_binding` ([380–385](../../../ports/windows/launcher.c#L380-L385)): `int pad` ([381](../../../ports/windows/launcher.c#L381)); `int action` ([382](../../../ports/windows/launcher.c#L382))
- `poll_bindings` ([386–400](../../../ports/windows/launcher.c#L386-L400)): `uint32_t state` ([387](../../../ports/windows/launcher.c#L387)); `const char *name` ([388](../../../ports/windows/launcher.c#L388))
- `show_page` ([401–419](../../../ports/windows/launcher.c#L401-L419)): `int opening_history` ([404](../../../ports/windows/launcher.c#L404)); `int first` ([408](../../../ports/windows/launcher.c#L408)); `HWND history` ([412](../../../ports/windows/launcher.c#L412))
- `init_paths` ([471–485](../../../ports/windows/launcher.c#L471-L485)): `DWORD length` ([479](../../../ports/windows/launcher.c#L479))
- `save_options` ([487–513](../../../ports/windows/launcher.c#L487-L513)): `char value[SCREEN_LAYOUT_TEXT_SIZE]` ([489](../../../ports/windows/launcher.c#L489)); `char bindings[AWDS_INPUT_TEXT_SIZE]` ([497](../../../ports/windows/launcher.c#L497))
- `start_game_process` ([536–582](../../../ports/windows/launcher.c#L536-L582)): `STARTUPINFOW startup` ([538](../../../ports/windows/launcher.c#L538)); `PROCESS_INFORMATION process` ([539](../../../ports/windows/launcher.c#L539)); `char value[SCREEN_LAYOUT_TEXT_SIZE]` ([540](../../../ports/windows/launcher.c#L540)); `char bindings[AWDS_INPUT_TEXT_SIZE]` ([543](../../../ports/windows/launcher.c#L543)); `SECURITY_ATTRIBUTES inherit` ([558](../../../ports/windows/launcher.c#L558)); `HANDLE log` ([559](../../../ports/windows/launcher.c#L559)); `BOOL started` ([563](../../../ports/windows/launcher.c#L563))
- `same_save_file` ([608–619](../../../ports/windows/launcher.c#L608-L619)): `HANDLE a` ([610](../../../ports/windows/launcher.c#L610)); `HANDLE b` ([611](../../../ports/windows/launcher.c#L611)); `BY_HANDLE_FILE_INFORMATION x` ([612](../../../ports/windows/launcher.c#L612)); `int same` ([613](../../../ports/windows/launcher.c#L613))
- `import_destination_path` ([623–641](../../../ports/windows/launcher.c#L623-L641)): `DWORD n` ([627](../../../ports/windows/launcher.c#L627)); `int drive` ([630](../../../ports/windows/launcher.c#L630)); `int rooted` ([631](../../../ports/windows/launcher.c#L631)); `int unc` ([632](../../../ports/windows/launcher.c#L632))
- `import_destination_state` ([642–649](../../../ports/windows/launcher.c#L642-L649)): `DWORD attributes` ([644](../../../ports/windows/launcher.c#L644)); `DWORD error` ([647](../../../ports/windows/launcher.c#L647))
- `show_import_error` ([651–667](../../../ports/windows/launcher.c#L651-L667)): `HANDLE log` ([655](../../../ports/windows/launcher.c#L655)); `char bytes[639]` ([657](../../../ports/windows/launcher.c#L657)); `DWORD n` ([657](../../../ports/windows/launcher.c#L657))
- `import_game_save` ([669–746](../../../ports/windows/launcher.c#L669-L746)): `OPENFILENAMEW picker` ([678](../../../ports/windows/launcher.c#L678)); `ImportDestination destination` ([690](../../../ports/windows/launcher.c#L690)); `ImportAction action` ([691](../../../ports/windows/launcher.c#L691)); `int already_active` ([699](../../../ports/windows/launcher.c#L699)); `DWORD staged_attributes` ([717](../../../ports/windows/launcher.c#L717)); `HANDLE child` ([723](../../../ports/windows/launcher.c#L723)); `DWORD status` ([725](../../../ports/windows/launcher.c#L725))
- `setup_controls` ([748–772](../../../ports/windows/launcher.c#L748-L772)): `int idle` ([750](../../../ports/windows/launcher.c#L750)); `HWND fallback` ([768](../../../ports/windows/launcher.c#L768))
- `safe_update_path` ([777–781](../../../ports/windows/launcher.c#L777-L781)): `DWORD a` ([779](../../../ports/windows/launcher.c#L779))
- `init_updates` ([783–808](../../../ports/windows/launcher.c#L783-L808)): `DWORD length` ([787](../../../ports/windows/launcher.c#L787))
- `stage_update_worker` ([810–825](../../../ports/windows/launcher.c#L810-L825)): `HGLOBAL resource` ([815](../../../ports/windows/launcher.c#L815)); `const void *data` ([816](../../../ports/windows/launcher.c#L816)); `DWORD size` ([817](../../../ports/windows/launcher.c#L817)); `HANDLE file` ([819](../../../ports/windows/launcher.c#L819)); `BOOL ok` ([821](../../../ports/windows/launcher.c#L821))
- `start_update_worker` ([827–838](../../../ports/windows/launcher.c#L827-L838)): `STARTUPINFOW startup` ([833](../../../ports/windows/launcher.c#L833)); `PROCESS_INFORMATION process` ([833](../../../ports/windows/launcher.c#L833))
- `handoff_update` ([840–852](../../../ports/windows/launcher.c#L840-L852)): `HANDLE worker` ([843](../../../ports/windows/launcher.c#L843))
- `check_updates` ([854–907](../../../ports/windows/launcher.c#L854-L907)): `char old_layout[SCREEN_LAYOUT_TEXT_SIZE]` ([869](../../../ports/windows/launcher.c#L869))
- `poll_update` ([909–926](../../../ports/windows/launcher.c#L909-L926)): `DWORD result` ([912](../../../ports/windows/launcher.c#L912))
- `stage_worker` ([936–961](../../../ports/windows/launcher.c#L936-L961)): `HGLOBAL handle` ([938](../../../ports/windows/launcher.c#L938)); `const void *data` ([939](../../../ports/windows/launcher.c#L939)); `DWORD size` ([940](../../../ports/windows/launcher.c#L940)); `DWORD length` ([942](../../../ports/windows/launcher.c#L942)); `HANDLE file` ([951](../../../ports/windows/launcher.c#L951)); `DWORD written` ([953](../../../ports/windows/launcher.c#L953))
- `prepare_rom` ([963–1033](../../../ports/windows/launcher.c#L963-L1033)): `DWORD length` ([976](../../../ports/windows/launcher.c#L976)); `OPENFILENAMEW picker` ([984](../../../ports/windows/launcher.c#L984)); `STARTUPINFOW startup` ([1014](../../../ports/windows/launcher.c#L1014)); `PROCESS_INFORMATION process` ([1015](../../../ports/windows/launcher.c#L1015))
- `poll_setup` ([1036–1060](../../../ports/windows/launcher.c#L1036-L1060)): `DWORD status` ([1041](../../../ports/windows/launcher.c#L1041))
- `start_drag` ([1062–1079](../../../ports/windows/launcher.c#L1062-L1079)): `RECT rect` ([1064](../../../ports/windows/launcher.c#L1064)); `POINT point` ([1065](../../../ports/windows/launcher.c#L1065)); `RECT grip` ([1066](../../../ports/windows/launcher.c#L1066)); `RECT bottom` ([1069](../../../ports/windows/launcher.c#L1069))
- `resize_screen` ([1081–1088](../../../ports/windows/launcher.c#L1081-L1088)): `int max_width` ([1083](../../../ports/windows/launcher.c#L1083)); `int max_height` ([1084](../../../ports/windows/launcher.c#L1084))
- `update_drag` ([1090–1103](../../../ports/windows/launcher.c#L1090-L1103)): `int dx` ([1092](../../../ports/windows/launcher.c#L1092)); `ScreenRect rect` ([1093](../../../ports/windows/launcher.c#L1093))
- `edit_key` ([1105–1122](../../../ports/windows/launcher.c#L1105-L1122)): `ScreenRect *rect` ([1110](../../../ports/windows/launcher.c#L1110)); `int dx` ([1111](../../../ports/windows/launcher.c#L1111)); `int dy` ([1112](../../../ports/windows/launcher.c#L1112))
- `create_control` ([1133–1155](../../../ports/windows/launcher.c#L1133-L1155)): `int history` ([1135](../../../ports/windows/launcher.c#L1135)); `int x` ([1136](../../../ports/windows/launcher.c#L1136)); `int w` ([1137](../../../ports/windows/launcher.c#L1137)); `HWND control` ([1138](../../../ports/windows/launcher.c#L1138)); `size_t length` ([1144](../../../ports/windows/launcher.c#L1144)); `int loaded` ([1150](../../../ports/windows/launcher.c#L1150))
