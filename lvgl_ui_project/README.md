# Weighing HMI screens

The firmware's screens, for editing in the LVGL Pro Editor. Open `screens/hmi_main.xml` first.

| Screen | Made from (`components/weight_ui/screens/`) |
| --- | --- |
| `hmi_main` | `screen_main.c` |
| `hmi_models` | `screen_models.c` |
| `hmi_model_edit` | `screen_model_edit.c` |
| `hmi_settings` | `screen_settings.c` |
| `hmi_wifi` | `screen_wifi.c` |
| `hmi_mqtt` | `screen_mqtt.c` |

- Buttons, inputs, keyboards, the slider, the switch, the dropdown and icons are the template's own components: `<button>`, `<text_input>`, `<keyboard>`, `<slider>`, `<switch>`, `<dropdown>`, `<monoicon>`. Edit one in `components/controls/` or `components/images/` and it changes on every screen.
- Colors, corner radius and icon size are shared with the template: `color_accent`, `color_dark_bg`, `color_dark_panel`, `color_dark_text`, `radius_default` and `icon_size` in `globals.xml`. The `hmi_*` colors are only for PASS / HIGH / LOW, captions and neutral buttons.
- The screens are made for the dark theme (`subject_theme_dark` = 1).
- `subject_hmi_field` also marks the active input box (blue border) and hides the cursor in the others, with the styles `hmi_style_input_active` and `hmi_style_cursor_off`.
- Parts made only for this HMI (cards, popups, WiFi rows) are in `components/hmi/`.
- Icons are the Lucide images `icon_*` (20 px; `icon_backspace` is 32 px). Example: `<monoicon src="icon_wifi" style_image_recolor="{color_accent}" />`.
- English and Japanese texts are in `translations.xml` (`en`, `jp`). Switch the language in the Editor's preview. The Japanese button on the settings screen only works on the device, after its callback is written in C.
- New kanji must be added to `symbols` of the five `hmi_font_14` ... `hmi_font_32` fonts in `globals.xml`. All kana are already there.
- The texts and numbers are sample data. The firmware sets the real ones.
- Keep the `name="..."` and `<event_cb>` items: the firmware code needs them to connect to the screen.
- In the preview you can click: cards, buttons and input boxes open their screens, popups and keyboards. Values are not saved or sent: the firmware does that.
- The WiFi icons show the signal in four steps with `hmi_wifi_icon`. `subject_hmi_wifi_level` (0 to 3) drives the ones for the current network. A lock marks networks that need a password.
- Popups are `components/hmi/hmi_*_popup.xml`. `subject_hmi_popup` in `globals.xml` says which one is open, `subject_hmi_field` which input the keyboard writes to.
- All keyboards are one component, `components/hmi/hmi_keyboard.xml`. Change it once and every screen and popup follows. `japanese="true"` adds the buttons for the two Japanese keyboards; the model name and the device name use it.
- Japanese 12-key (`hmi_kana_keyboard.c`): tap again or flick, `小゛゜` for marks and small kana. Japanese QWERTY (`hmi_romaji_keyboard.c`): `ka` gives か, `kka` っか, `nn` ん, `xa` or `la` ぁ. The かな / カナ buttons choose hiragana or katakana. The keys show in the preview at once, but typing needs a build (Ctrl+B), because it is C code.
- `hmi_keyboard.c` removes the Arabic key that the Editor's LVGL adds to its keyboard. This also needs a build in the preview.
- Not converted: the loading overlay, the short messages after NEW LOT, and the placeholder texts in the input boxes (LVGL cannot translate those from XML).
- `components/lvgl_ui` compiles the exported C code with the firmware. Export with Ctrl+B and commit the generated `.c`, `.h` and `.cmake` files too; `.gitignore` only leaves out the preview build. The device still shows the old screens until `weight_ui` calls the new ones.

---

# LVGL Pro — Project Template

A ready-to-use starting point for a new **LVGL Pro** project. Instead of an empty
folder, you get a small **design system**, a set of reusable **components**, and an
example screen — already wired up so you can start building your own UI right away.

Target display: **1280 × 800**, `lvgl_version` 9.6.0.

## What's inside

- `globals.xml` — the design system: spacing/shape constants, colors, fonts, styles,
  and the subjects the UI binds to (theme, brightness, …)
- `components/` — thin, reusable wrappers with a minimal API:
  - `layout/` — `base_box`, `container`, `panel`, `row`, `column`
  - `typography/` — `h1`…`h5`, `text`
  - `controls/` — `button`, `slider`, `arc`, `bar`, `switch`, `checkbox`,
    `dropdown`, `text_input`, `text_box`, `keyboard`
  - `list/` — `list`, `list_item`, `list_section`, `list_separator`
- `screens/` — `screen_components`, a demo screen showing the components in use
- `tests/` — two example UI tests; see [`tests/README.md`](tests/README.md)
- `fonts/` — Montserrat (Regular/Medium/SemiBold/Bold), compiled in
- `images/icons/` — Lucide icons as **SVG**, rasterized to size by `<convert>`;
  see [`images/icons/README.md`](images/icons/README.md)

## Where to start

Open **`screens/screen_components.xml`** to see the components in action, then look at
**`globals.xml`** to understand the design system everything is built on. Edit the XML,
add your own screens and components, and watch the result live in the built-in simulator.

## Testing

Tests are `<test>` XML files in a `tests/` folder (see `tests/README.md`). Run them headlessly — no Editor needed,
which is what makes them useful in CI and for AI agents:

```bash
lvglpro run-all-tests .
lvglpro run-test . tests/test_slider_drag.xml
```

See [`tests/README.md`](tests/README.md) for the step reference and the
gotchas worth knowing before you write your own.

## Export, Compile, Run

- **Ctrl+B or Hammer icon** exports C code from XML and recompiles the custom C code. The first time, the Editor installs
  **emsdk** to compile your C to **WASM** that the Editor can run in the preview. The exported C code is ready
  to be integrated in your application. See the [Integration guide](https://lvgl.io/docs/pro/integration/using-exported-c-code)

- **F5** (or **Run / Start Debugging**) launches the built-in simulator in a new window so you can
  run and debug the C code. See [`sim/README.md`](sim/README.md) for how the simulator works and how
  to build it from the command line.

## Design mode

Switch to **Design mode** from the top header to lay out screens visually with
**drag-and-drop** editing instead of writing XML by hand.

## Learn more

Check out the docs at **<https://lvgl.io/docs/pro>**. These are the key pages to learn XML:

- [XML overview](https://lvgl.io/docs/pro/syntax/overview): Basics of the syntax
- [Components](https://lvgl.io/docs/pro/syntax/components), [Widgets](https://lvgl.io/docs/pro/syntax/widgets) and [Screens](https://lvgl.io/docs/pro/syntax/screens): The basic building blocks of a UI
- [Built-in widgets](https://lvgl.io/docs/pro/built_in_widgets): the XML API of `lv_obj`, `lv_button`, `lv_slider`, etc, and all the style properties
- [Styles](https://lvgl.io/docs/pro/syntax/styles) and [Constants](https://lvgl.io/docs/pro/syntax/constants): To make UIs more maintainable
- [Data binding](https://lvgl.io/docs/pro/syntax/data-binding): Connect the UI to your application data
- [Testing](https://lvgl.io/docs/pro/syntax/testing) and the [CLI](https://lvgl.io/docs/pro/cli): To validate your work automatically
- [AI integration](https://lvgl.io/docs/pro/ai): For agents to learn how to work effectively with LVGL Pro and the XML

The [**lvgl/lvgl_pro**](https://github.com/lvgl/lvgl_pro) repository is also worth checking. It contains examples, tutorials, and 
[`lvgl_widgets_xml/`](https://github.com/lvgl/lvgl_pro/tree/master/lvgl_widgets_xml) with the XML schema of LVGL's built-in widgets. 
Both humans and agents can check exactly which properties, enums, styles, and other elements are available. See
[lv_slider.xml](https://github.com/lvgl/lvgl_pro/blob/master/lvgl_widgets_xml/v9.6.0/lv_slider.xml) as an example. 
AI agents can clone the whole repo or get only one file.


