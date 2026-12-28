# Contributing

Thank you for your interest in contributing to the **Unreal Essential Suite**!

## How to Contribute

1. **Fork** the repository and create a feature branch from `main` (e.g. `feat/short-description` or `fix/short-description`).
2. **Keep changes focused and minimal** — one concern per pull request.
3. **Never commit build artifacts**: Do not commit `Intermediate/`, `Saved/`, `DerivedDataCache/`, `*.pdb`, or IDE caches.
4. **Follow Unreal Engine C++ conventions**: Use `UPROPERTY` / `UFUNCTION` accurately, prefer `TObjectPtr<>` for UObject members in UE 5.x, and guard editor dialogs behind `!FApp::IsUnattended() && !GIsAutomationTesting`.
5. **Run headless automation tests** (when the plugin includes tests) before opening a PR:
   ```bat
   UnrealEditor-Cmd.exe "<YourProject>.uproject" -NullRHI -NoSound -unattended -nopause -ExecCmds="Automation RunTests <PluginName>; Quit" -TestExit="Automation Test Queue Empty"
   ```
6. **Open a Pull Request** describing *what* changed, *why*, and how you verified it (including UE version and test output).

## Reporting Bugs & Requesting Features

Use the GitHub Issue templates under `.github/ISSUE_TEMPLATE/` and include:
- Unreal Engine version (e.g. `5.8.4`)
- Plugin version / commit hash
- Steps to reproduce or clear use case
- Relevant log excerpts (without secrets or local paths)

## Code of Conduct

Please review and follow our [Code of Conduct](CODE_OF_CONDUCT.md).