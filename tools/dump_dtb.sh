#!/bin/bash
# Dump QEMU's generated device tree to qemu.dtb and decompile it to qemu.dts.
# Uses the same machine/cpu as debug.sh. Extra args are passed to QEMU,
# e.g. `./dump_dtb.sh -m 2G -smp 4`.
set -euo pipefail

DTB=${DTB:-qemu.dtb}
DTS=${DTS:-qemu.dts}

qemu-system-aarch64 \
    -machine virt,gic-version=3,dumpdtb="$DTB" \
    -cpu cortex-a57 \
    -nographic \
    "$@"

dtc -I dtb -O dts -o "$DTS" "$DTB"
echo "wrote $DTB and $DTS"
