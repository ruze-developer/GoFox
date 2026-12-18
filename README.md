# GoFox
GoFox is a cross-platform browser foundation built with Qt 6, C++20, QML and Qt WebEngine.

## Milestone 0.1
- Qt Quick desktop shell
- Chromium web rendering through Qt WebEngine
- Multi-tab model and address/search input
- Back, forward, reload and bookmark actions
- SQLite history/bookmark storage foundation
- CMake and GitHub Actions build matrix

## Requirements
Qt 6.6+ modules: Quick, QuickControls2, WebEngineQuick, Sql; CMake 3.24+; C++20.

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$QT_ROOT"
cmake --build build --config Release
```

This is an early development build, not a hardened daily-use browser. Certificate policy, permission prompts, profile isolation, downloads and mobile engine adapters remain planned work.
