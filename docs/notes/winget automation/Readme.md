# Winget Workflow

Publish a YAML manifest that describes your installer to Microsoft's community
repository on GitHub. Once the pull request is merged, anyone can run winget
install YourName.YourApp.

The installer needs a public, stable download URL for each version. GitHub
Releases works well. winget downloads the file from that URL and checks its
SHA256 hash, so the file at a URL must never change.

Supported formats include MSI, MSIX, MSIX bundles, EXE installers that can run
silently (Inno Setup, NSIS and similar), ZIPs and portable .exe files.

## Generate the manifest with WingetCreate

WingetCreate is Microsoft's official tool for this.
Install it, then run `wingetcreate new` and answer the prompts.

```
winget install wingetcreate

```

Give it your installer URL. It downloads the file, works out the hash and
installer type, and asks for the publisher, package name, license, description
and so on.

At the end, it asks whether to submit the manifest. If you say yes, it opens
the pull request to the community repository for you. If you don't pass a
GitHub token with --token, it asks you to sign in through a web page.

## Test before submitting (recommended)

Run `winget settings --enable LocalManifestFiles` once in an admin shell so
winget will accept local manifests.

Check the syntax with `winget validate --manifest <path>`. Then install from
your manifest with `winget install --manifest <path>`.

You can also test in a clean environment: the repository's
`Tools\SandboxTest.ps1` script installs your manifest inside Windows Sandbox and
validates it as well.

## Submit the PR (if WingetCreate didn't already)

- Fork https://github.com/microsoft/winget-pkgs.
- Put your files under `manifests\<first lower case letter of publisher>\<publisher>\<package>\<version>\`,
  for example `manifests/j/JaneDoe/CoolTool/1.0.0/`.

Each PR can contain only one manifest. First check that the package isn't
already in the repo and doesn't have an open PR.

## Review

Bots validate the manifest and check that the package follows the repository's
policies and isn't known malware. A person may also review it. If the bots flag
a problem, fix it and push to the same PR. After the PR is merged, the package
usually becomes installable within a few hours.

## Automation

For each new version, run `wingetcreate update <PackageId> -u <new-url> -v <new-version> --submit`.
It's easy to run in CI with a GitHub token, so a pipeline can submit the PR
automatically on every release. Community tools like Komac and the "WinGet
Releaser" GitHub Action can do the same thing from a GitHub release.

See example actions and manifests in this folder.

