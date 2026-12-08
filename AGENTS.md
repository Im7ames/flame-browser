# Flame release policy

For each requested feature or user-visible minor change, push the tested change to main and publish a stable GitHub Release from that exact commit. Group changes delivered together into one release. Carry patch-only fixes into the next qualifying release.

Use v0.1.0 for the first feature release. For subsequent feature or minor releases, increment the minor version and reset the patch number. Check existing remote tags and releases before choosing a version.

Follow Kube's release sequence. Verify the push build, create the increasing tag at the tested SHA, and publish a GitHub Release with notes describing user-visible changes and validation. Publishing triggers the existing Publish app release workflow. Use a user credential that triggers GitHub release events.

Follow the release run through completion. Verify that the Windows, macOS and Linux archives, signed Android APK and SHA256SUMS are attached and that the release notes link to the downloads. Retry recoverable failures at the same tag. Report any signing or permission blocker explicitly.
