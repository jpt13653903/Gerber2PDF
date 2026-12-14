# Contributing to Gerber2PDF

[Suggestions] and [pull-requests] are always welcome.  Consult the
"[help wanted]" issues for stuff that is slightly higher priority.

## General Workflow

If you'd like to make contributions to the project, the preferred method is to
create a fork, make the changes and then [create a pull request] for that fork.

## Dependencies

Please keep dependencies to an absolute minimum.  The vision is that the target
user can download a single executable file and then use it.  Any framework or
library in use should either be so standard that all target systems are
guaranteed to have it (C run-time, Win32 API on Windows, POSIX Threads on
Linux, etc.) or statically linked into the project binary.

Another reason is to ease the build process for developers.  Developers should
be able to clone the repository and run "make", without installing anything
other than the C++ compiler.

[Suggestions]: https://github.com/jpt13653903/Gerber2PDF/issues
[pull-requests]: https://github.com/jpt13653903/Gerber2PDF/pulls
[help wanted]: https://github.com/jpt13653903/Gerber2PDF/issues?q=is%3Aissue+is%3Aopen+label%3A%22help+wanted%22
[create a pull request]: https://github.com/jpt13653903/Gerber2PDF/pulls

