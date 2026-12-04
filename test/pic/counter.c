// Copyright 2026 Uber Technologies, Inc.
// Licensed under the MIT License

// Taking the address of a global variable needs position-independent code in
// a shared library: without -fPIC, x86_64 emits R_X86_64_64 and aarch64 emits
// R_AARCH64_ADR_PREL_PG_HI21, which ld.lld rejects in a shared object.
int counter;

int *counter_addr(void) { return &counter; }
