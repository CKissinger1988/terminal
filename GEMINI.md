# Multi-Engine AI Coding Terminal Rules

This project integrates AI coding capabilities directly into the Windows Terminal native application.

## Architectural Mandates
- **Native over Web:** Prefer C++/WinRT and XAML for UI when possible. Use WebView2 only for complex rich-text rendering or integrated web tools.
- **Engine Abstraction:** Maintain a clear interface for AI Engines (Mock, TGPT, Gemini) to ensure model-agnosticism.
- **Context Awareness:** The AI should have read access to all project repositories in `D:/` for cross-repo coding assistance.
- **Performance:** Ensure AI features do not block the terminal's main rendering loop or input processing.

## Tech Stack
- **Language:** C++ (WinRT), C# (Settings/WPF)
- **UI:** XAML (WinUI 2/3)
- **AI Engines:** Integrated via custom adapters calling local tools (tgpt) or APIs (Gemini).

## Build Instructions
- Use `OpenConsole.slnx` or `Scratch.sln` in Visual Studio 2022.
- Deployment via the `.appx` package or direct debug execution.
