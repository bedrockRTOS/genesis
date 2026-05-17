# Genesis Roadmap

## v0.1.0: Minimum viable bootloader

- [x] RV64GC and RV32IMA support from a single codebase, selected at build time
- [x] M-mode bare-metal boot path
- [x] S-mode boot path via OpenSBI (SBI ecall wrappers)
- [x] NS16550A UART driver for QEMU virt
- [x] HAL abstraction layer (`platform_*` behind `hal_*`)
- [x] Structured logger with levels and source attribution
- [x] Panic handler independent of the logger
- [x] CLINT mtime reader and microsecond busy-wait
- [x] Linker scripts for RV32 and RV64
- [x] Makefile: `build`, `run`, `debug`, `clean`, `size`, `disasm`
- [x] GDB integration via `make debug`

## v0.2.0: DTB parsing and memory map

- [ ] Minimal FDT/DTB parser (read-only traversal, no libfdt)
- [ ] Memory region discovery from `/memory` node
- [ ] UART node discovery with base address extraction
- [ ] Platform descriptor populated from DTB at runtime
- [ ] Boot log reports discovered memory regions and peripherals

## v0.3.0: Raw kernel image loading

- [ ] Kernel image header validation (magic bytes, version field)
- [ ] Relocation: copy kernel to execution address if load address differs
- [ ] Pre-jump environment: clear BSS, pass hartid and DTB in a0/a1
- [ ] Jump-to-kernel with correct privilege level
- [ ] Boot log reports load address, entry point, image size

## v0.4.0: VirtIO block device

- [ ] VirtIO MMIO transport (queue setup, descriptor management)
- [ ] VirtIO block driver (read-only, polling mode)
- [ ] Load kernel from block device instead of fixed RAM address
- [ ] Block read error detection and reporting

## v0.5.0: Configuration and multi-boot

- [ ] Simple INI-style config parser (no dynamic allocation)
- [ ] Boot entry selection with timeout and UART menu
- [ ] Boot variables: kernel path, kernel arguments, DTB path override
- [ ] Fallback to first valid entry on bad config
