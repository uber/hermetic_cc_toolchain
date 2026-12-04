# Copyright 2026 Uber Technologies, Inc.
# Licensed under the MIT License

# Tests that shared libraries are linked from position-independent objects.
# The toolchain enables supports_pic together with supports_dynamic_linker, so
# Bazel compiles .pic.o objects (with -fPIC) for shared libraries. Without it,
# Bazel reuses the non-PIC objects, which works where zig emits PIC by default
# (linux-gnu) but fails on linux-musl:
#   ld.lld: error: relocation R_X86_64_64 cannot be used against symbol
#   'counter'; recompile with -fPIC

load("@hermetic_cc_toolchain//rules:platform.bzl", "platform_binary")

cc_binary(
    name = "libcounter.so",
    srcs = ["counter.c"],
    linkshared = True,
    tags = ["manual"],
)

[
    platform_binary(
        name = "libcounter_{}".format(name),
        src = "libcounter.so",
        platform = platform,
    )
    for name, platform in [
        ("linux_amd64_musl", "//libc_aware/platform:linux_amd64_musl"),
        ("linux_arm64_musl", "//libc_aware/platform:linux_arm64_musl"),
        ("linux_amd64_gnu.2.28", "//libc_aware/platform:linux_amd64_gnu.2.28"),
    ]
]
