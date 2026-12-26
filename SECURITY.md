# Security Policy

## Reporting a Vulnerability

If you have found and verified an exploitable security vulnerability in HandBrake or our website (https://handbrake.fr), please use the "Report a vulnerability" button on the [Security Tab](https://github.com/HandBrake/HandBrake/security) above.

Contributors to this project are also available in [#handbrake on Libera.chat IRC](https://libera.chat/) (irc://irc.libera.chat:6697/#handbrake).
Please note, #handbrake and #handbrake-dev are public so details should only be sent to contributors via private message.

## What We Accept as a Security Report

We only accept security reports that include a **verified exploit**: a working proof of concept, which you have run yourself against a supported version, showing that an attacker can cause real security harm (for example, executing code, accessing or modifying data they should not be able to etc). It does not need to be polished, but it must demonstrate an impact beyond a crash.

Your report must include:

 - The affected version or commit, and the operating system.
 - Step-by-step instructions, along with any files or scripts needed to reproduce the exploit.
 - What the attacker gains, and what the victim must do for the attack to work.

The following are **not sufficient** on their own:

 - Output from a security scanner, static analyser, fuzzer or AI tool.
 - A crash, including a memory-related one (such as an out-of-bounds access, null pointer dereference or AddressSanitizer report), without a demonstrated exploit.
 - Theoretical attacks, or claims that a bug "could potentially" be exploited.

You are welcome to use automated or AI-based tools in your research, but you must verify the results yourself and understand what you are submitting.

Crashes without a verified exploit are still bugs we want to hear about. Please report them on our public [issue tracker](https://github.com/HandBrake/HandBrake/issues) instead and pull requests that "harden" the code without negative consequence are welcome. 

### Third-Party Libraries

Vulnerabilities in third-party libraries, such as FFmpeg or x264, should be reported to the project that maintains them. Report them to us only if the exploit is specific to HandBrake, for example because of how we use or build the library, or a patch we apply to it.

## Responsible Disclosure

We kindly ask that you use responsible disclosure practices when alerting us to any security related issues.
This allows us time to investigate and take corrective action where necessary. 

Our goal is to deal with any issues reported as quickly as possible.  If you do not receive a direct response from us within 7 days, please follow up with us as we may not have received the message.

## Policy Notes

 - HandBrake is a volunteer project and is not funded. We do not operate a bug bounty program and do not provide monetary rewards for vulnerability reports.
 - Security reports without a verified exploit, or that are frivolous, speculative or lack sufficient information to be actionable, may be closed without further correspondence.
 - When a new version of HandBrake is released, all earlier versions become end-of-life and are no longer supported.
 - Releases are ad-hoc and do not follow any set release schedule.
 - Any new releases will be published on our website and here on the [GitHub releases](https://github.com/HandBrake/HandBrake/releases) page. They will also be available via in-app software updates usually within a few days of a release being published. 
 - Any security issues will be noted in our [Release Notes](https://github.com/HandBrake/HandBrake/releases), and if relevant an advisory may also be published on our [GitHub Security Page](https://github.com/HandBrake/HandBrake/security).
 - We do not provide responses to security questionnaires or security-scanning requests, and we do not provide security scan results.
 
## Versions

We accept bug reports (including security reports) for the following versions:

| Version                | Accepts Reports    |
| ---------------------- | ------------------ |
| git main (development) | :white_check_mark: |
| 1.12.x                 | :white_check_mark: |
| Earlier Releases       | :x:                |
