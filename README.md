# Codex-creations

A polished browser-based video analyzer built with HTML, CSS, and JavaScript.

## Modes

### 1) Scene breakdown
- Upload a local video.
- Sample frames across the timeline.
- Estimate brightness, dominant color tendency, and motion intensity.
- Show per-frame thumbnails and quick stats.

### 2) License plate recognition mode
- Detect plate-like rectangular regions from sampled frames.
- Attempt OCR extraction for top-ranked detected plate crops.
- Rank results and show best candidates with confidence.

## JSON export

After analysis, click **Download JSON Report** to save a structured report locally:
- Scene mode export includes per-frame metrics (brightness, dominant tone, edge density, average RGB).
- LPR mode export includes detected candidates, confidence, OCR reads, and best candidate metadata.

## Files

- `index.html` — UI and controls.
- `styles.css` — visual design and responsive layout.
- `app.js` — analysis engine (scene + LPR modes) and JSON export.
- `serve.sh` — run the app bound to `0.0.0.0` so it is reachable by IP on your network.
- `test_server.sh` — quick local server smoke test.

## Run locally

```bash
./serve.sh
```

Optional custom port:

```bash
./serve.sh 9000
```

`serve.sh` prints both localhost and LAN URLs, for example:
- `http://127.0.0.1:8000`
- `http://192.168.1.25:8000`

## Quick test

```bash
./test_server.sh
```

This confirms the app serves successfully on localhost.

## Important notes

- LPR is a **best-effort client-side heuristic** and not equivalent to production ALPR systems.
- OCR uses `tesseract.js` from CDN when available; if blocked/offline, OCR falls back gracefully.

## Game Boy Advance ROM

This repository also includes **ASCII Racer**, a tiny Game Boy Advance racing game whose visible graphics are drawn from keyboard symbols.

- `gba/ascii_racer.gba` — generated ROM output created locally by `./gba/build_gba.sh` (not committed because some hosts reject binary files).
- `gba/gba_ascii_racer.c` — Mode 3 game code, text renderer, input handling, scoring, obstacle movement, and crash/restart logic.
- `gba/startup.S` — GBA header and startup entry point.
- `gba/build_gba.sh` — rebuilds the ROM with Clang/LLD, patches the GBA header checksum, and fails if the generated ROM exceeds 32 MiB.
- `make_gba_download.sh` — Codex Cloud helper that builds the ROM and creates `ascii_racer_gba.zip` for download.
- `.devcontainer/` — GitHub Codespaces configuration that installs the Clang/LLVM tools needed to build the ROM.

### Get the `.gba` file

The ROM binary is intentionally not stored in Git. To get the playable file, clone or download this repository, then build it locally:

```bash
./gba/build_gba.sh
```

That command creates `gba/ascii_racer.gba` on your machine. Open that generated file in a Game Boy Advance emulator or copy it to compatible flash-cart hardware.

### Get the file from GitHub Codespaces or another cloud workspace

GitHub Codespaces is supported by the included `.devcontainer` setup. When the codespace is created, it installs `clang`, `ld.lld`, `llvm-objcopy`, and `python3`. If you opened the codespace before this file existed, run **Codespaces: Rebuild Container** from the command palette, or run `./.devcontainer/setup-gba-tools.sh` from the repo root.

If you are using a cloud editor or hosted terminal, such as GitHub Codespaces, Replit, Gitpod, or another browser-based workspace:

1. Open the workspace terminal.
2. Build the ROM:

   ```bash
   ./gba/build_gba.sh
   ```

3. For the easiest Codex Cloud download, make a ZIP package:

   ```bash
   ./make_gba_download.sh
   ```

4. Download `ascii_racer_gba.zip` from the Codex Cloud file browser or artifacts panel, then unzip it on your computer. The ZIP contains `ascii_racer.gba`.

You can also download the generated file named `gba/ascii_racer.gba` directly from the workspace file browser if your cloud editor supports single-file downloads.

If the build command says `clang`, `ld.lld`, or `llvm-objcopy` is missing in GitHub Codespaces, rebuild the dev container or run `./.devcontainer/setup-gba-tools.sh`; in other cloud environments, install LLVM/Clang and then run `./gba/build_gba.sh` again.

Controls:
- **Left / Right** — move the `/#\` car.
- **A or Start** — start or restart.

### Rebuild the ROM

Run the build script any time you change the source:

```bash
./gba/build_gba.sh
```

The generated ROM is ignored by Git, so pushes only include source files and build scripts. The build script also verifies that `gba/ascii_racer.gba` stays under the 32 MiB Game Boy Advance ROM size limit.
