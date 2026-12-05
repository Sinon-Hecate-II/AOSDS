# Main-menu dispatch: follow a button from input to the next screen

[Contributor index](../README.md) · [Walkthrough index](README.md)

Read [the main menu guide](../main-menu.md) first for page IDs and action kinds. This walkthrough explains the native control flow; it does not rename the original addresses or infer meanings for unknown fields.

## Three identifiers that must not be confused

| Value | Representation | Used by |
|---|---|---|
| Screen | `enum PortFrontScreen` | Native dispatch in `port_front_input` and draw routines. |
| Page | `data_021599d0->page` | Original menu page builder and page transition. |
| Row / action | `button->id` / `page.entries[id].kind` | Row selects a button; kind identifies the action. |

The screen and launch enums are declared in [frontend.h](../../../ports/runtime/frontend.h). A launch return is a request to the host, not a screen number. Zero (`PORT_FRONT_STAY`) means keep running the front end.

## 1. Sample input

[`port_front_input`](../../../ports/runtime/frontend.c#L561-L596): `held` is a DS keypad bitmask, not a host scancode. The `block_confirm` branch suppresses stale A/B/Start presses until they are released. Start is mapped to A outside Design Map and Combat. `port_input_update` derives `pressed`, `held`, and `repeat`; use pressed for one-shot actions and repeat for navigation. Individual mode branches return before the generic menu branch. War Room and Survival consume `launch_pending` and clear it so a launch is not repeated. The last branch stores `previous`, dispatches `MainMenu_HandleKeys`, and refreshes help only if selection changed. While `opening` or `flipFrames` is nonzero, generic input is ignored.

## 2. Build a page and bind its controls

[`build_page`](../../../ports/runtime/frontend.c#L403-L433) selects an original builder based on `number`; page 12 is constructed locally. Continue is hidden if its corresponding save/checkpoint is absent. Campaign uses occupied-slot bits for Start and Continue. `bind_buttons` is called last so the callbacks see the final `hidden` fields.

[`bind_buttons`](../../../ports/runtime/frontend.c#L486-L493) clears the old button array, recovers the remembered row from `cursors[page]`, and rejects a stale out-of-range or hidden row. The loop assigns each row an ID, active flag, and callbacks. The final while-loop seeks a visible row; `MenuButton_Select` and `MainMenu_ShowHelpText` update selection and help. Do not add active buttons beyond `page.entryCount`.

## 3. Dispatch a confirmation or cancellation

[`confirm`](../../../ports/runtime/frontend.c#L441-L477): local `p` is the page and `kind` is the action. Page 0 requests a flip to the corresponding mode submenu. Page 6 routes Wireless/Design Room to submenus, and starts the other system modes directly. Campaign Start branches to difficulty selection only when the retail save and unlock flag permit it. Continue in War Room/Versus obtains a map ID from the matching suspend namespace, sets that namespace, then returns the launch via `launch_pending`. Combat Start can go directly to the arena or a difficulty page depending on flag 41. Unimplemented routes fall through to `PORT_FRONT_NOTICE`; the notice is not evidence of implemented functionality. The mode-specific resource open calls can fail and report diagnostics.

[`cancel`](../../../ports/runtime/frontend.c#L478-L485) remembers the current row and chooses the parent. Versus battle-type returns to page 3; Survival type returns to page 4; Combat difficulty returns to page 5. Top-level pages return to title. Wireless and Design Room return to System Menu, other submenus to Battle Menu.

[`MainMenu_StartPageFlip`](../../../ports/runtime/frontend.c#L434-L439) stores the source cursor and previous/next page, sets slide direction and starts a 16-frame transition. Rendering advances the transition; do not bypass it by changing the page number in a key callback.

## 4. Render at original coordinates

[`Gx_DrawTexturedQuadFormat`](../../../ports/runtime/frontend.c#L599-L619) is an adapter for the original 4bpp textured-quad producer. `w/h = 8 << size` convert texture size codes to pixels. `address` is a byte offset into the labels atlas; `palette` is a 32-byte-aligned byte offset. `sx/sy` choose flipped source pixels and the nibble shift selects a 4-bit index. Index zero is transparent. `px/py` are clipped to 256×192. `intro_scale` is fixed point with 4096 representing unity; `fold` is the page-turn squash factor. `draw_failed` signals unsupported/bad texture parameters, not a normal hidden item.

[`port_front_click`](../../../ports/runtime/frontend.c#L739-L798) handles lower-screen touch paths; [`port_front_draw`](../../../ports/runtime/frontend.c#L639-L723) and [`port_front_draw_top`](../../../ports/runtime/frontend.c#L847-L874) render the respective logical buffers. Keep menu hitboxes consistent with original row positioning. Keep the main-mode menu layout shared; the Versus map selector is an intentional single-screen exception documented in [Versus](../versus.md).

## Change checklist

When adding a menu action, identify the page, kind, screen state, save availability, input handler, both draw handlers and return route. Test opening, confirm, cancel, hidden Continue, page-turn input gating and single/dual parity. Do not change a page builder merely to hide a native resource-loading failure.
