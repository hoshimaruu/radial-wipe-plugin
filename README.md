# Radial Wipe (Premiere Pro Plugin)

A custom reimplementation of the classic **Radial Wipe** effect that was removed in newer Premiere Pro versions (24.xx+).

This plugin was created to restore circular progress/wipe functionality for projects that rely on it.

---

## Features

- Radial wipe based on angle progression
- Adjustable:
  - Anchor Point
  - Completion (%)
  - Start Angle
  - Direction (Clockwise / Counter-clockwise)
- Works with rasterized media (PNG, PSD, rendered clips)

---

## Limitations

- CPU only (no GPU acceleration yet)
- Limited support for:
  - Premiere native shape layers (may flicker)
  - Some video pipelines depending on format
- Behavior may vary due to Adobe's low-level SDK limitations

---

## Background

I remade the radial wipe from scratch since older versions and Adobe’s obsolete presets no longer work reliably.  
This project is based on the **Quick Vignette** sample from the Adobe SDK, adapted and modified for radial wipe behavior.

---

## Installation

1. Build the plugin in **Release | x64**
2. Copy the `.aex` file to: ```C:\Program Files\Adobe\Common\Plug-ins\7.0\MediaCore\```

3. Restart Premiere Pro
4. Apply the effect from the Effects panel

---

## 🛠 Requirements

- Adobe Premiere Pro (tested on 2024–2026)
- Adobe After Effects / Premiere Pro SDK (not included)

> The SDK is not included due to licensing restrictions.  
> Download it from Adobe's official site.

---

## 🐞 Known Issues

- Flickering may occur on **native Premiere shape layers**
- Works best with **rasterized assets**
- Edge cases may appear depending on pixel format

---

## 📣 Contributing / Feedback

If you encounter bugs or issues, feel free to open an issue or reach out.  
Feedback helps improve stability and compatibility.

---

## 📄 License

This project includes code derived from:

**Quick Vignette**  
Copyright (c) 2016 Bartlomiej Walczak  
Licensed under the MIT License.

See `LICENSE` for full details.

---

## 🙏 Credits

- Adobe SDK sample: *Quick Vignette*
- Original concept adapted and rebuilt by **hoshimaru**
3. Restart Premiere Pro
4. Apply the effect from the Effects panel

---

## Requirements

- Adobe Premiere Pro (tested on 2024–2026)
- Adobe After Effects / Premiere Pro SDK (not included)

> The SDK is not included due to licensing restrictions.  
> Download it from Adobe's official site.

---

## Known Issues

- Flickering may occur on **native Premiere shape layers**
- Works best with **rasterized assets**
- Edge cases may appear depending on pixel format

---

## Contributing / Feedback

If you encounter bugs or issues, feel free to open an issue or reach out.  
Feedback helps improve stability and compatibility.

---

## License

This project includes code derived from:

**Quick Vignette**  
Copyright (c) 2016 Bartlomiej Walczak  
Licensed under the MIT License.

See `LICENSE` for full details.

---

## Credits

- Adobe SDK sample: *Quick Vignette*
- Original concept adapted and rebuilt by **hoshimaru**