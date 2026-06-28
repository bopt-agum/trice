# Pico 2 (RP2350A) Trice example

This example shows how to run Trice on a Raspberry Pi Pico 2 (RP2350A) with direct RTT output.

## Prerequisites

- `PICO_SDK_PATH` points to a local `pico-sdk` checkout
- A working ARM embedded toolchain compatible with your Pico SDK setup
- CMake and Ninja/Make available on your host
- OpenOCD available in the Docker setup used by `make openocd`

## Build

```bash
cd examples/Pico2_RP2350A
chmod +x build.sh
./build.sh
```

The build creates UF2/ELF/BIN files in `examples/Pico2_RP2350A/build/`.

## Flash and read traces over RTT

1. Flash `pico2_rp2350a_trice_example.elf` to your Pico 2.
2. Start OpenOCD

```bash
openocd -f interface/cmsis-dap.cfg -f target/rp2350.cfg \
                        -c "adapter speed 5000" \
                        -c "bindto 0.0.0.0" \
                        -c "init" \
                        -c "reset halt" \
                        -c "rtt setup 0x20000000 0x00080000 \"SEGGER RTT\"" \
                        -c "rtt start" \
                        -c "rtt server start 9090 0"
```

3. Decode the RTT stream with the Trice tool:

```bash
trice log -p TCP4 -args 172.18.0.2:9090 -pf none -i ../../demoTIL.json -li ../../demoLI.json
```

4. Start debugger
```bash
arm-none-eabi-gdb build/pico2_rp2350a_trice_example.elf -ex "target remote 172.18.0.2:3333" -ex "continue"
```

If your container uses another IP or RTT port, use the values printed by OpenOCD.

The trace as following must be produced:
```
Jun 28 17:50:50.396613  TCP4:                main.c    37 4276,957_986 Pico 2 RP2350A Trice example started
Jun 28 17:50:50.896743  TCP4:                main.c    40 4276,957_986 heartbeat=0
Jun 28 17:50:51.996149  TCP4:                main.c    40 4276,957_986 heartbeat=1
Jun 28 17:50:52.897655  TCP4:                main.c    40 4276,957_986 heartbeat=2
Jun 28 17:50:53.896906  TCP4:                main.c    40 4276,957_986 heartbeat=3
```
