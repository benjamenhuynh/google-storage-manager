# Google Storage Manager

This desktop C++ project is meant to help with Google storage by reviewing unread Gmail. I’m also using it to learn object-oriented design patterns and write better code.

## Google setup

1. Enable the Gmail API in the Google Cloud project.
2. Configure Google Auth Platform for an external app and add your account under **Audience → Test users**.
3. Create an OAuth client with application type **Desktop app**.
4. Save the downloaded client JSON as `credentials.json` in this folder. Keep it private and do not commit it.

The planned Gmail access uses the `https://www.googleapis.com/auth/gmail.modify` scope. OAuth sign-in and unread-message cleanup are still being developed. The `.gitignore` excludes `credentials.json` and `token.json`.

## Build and run

This project expects macOS, Xcode Command Line Tools, and `curl-config` (provided by macOS or Homebrew curl).

```sh
make
make run
```

## Build and run from VS Code

Install the recommended **CodeLLDB** extension. Use **Cmd+Shift+B** to build, run the **Run Google Storage Manager** task from the Command Palette, or press **F5** to build and debug.
