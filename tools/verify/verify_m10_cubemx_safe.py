#!/usr/bin/env python3
"""Read-only protection gate for M10 STM32CubeMX regeneration."""
from pathlib import Path
import sys
import re
import xml.etree.ElementTree as ET

R = Path(__file__).resolve().parents[2]


def check(test, message):
    if not test:
        raise RuntimeError("M10 CubeMX guard FAIL: " + message)


def read(path):
    return (R / path).read_text(encoding="utf-8")


def user_zone(source, label):
    begin = "/* USER CODE BEGIN " + label + " */"
    end = "/* USER CODE END " + label + " */"
    check(source.count(begin) == 1 and source.count(end) == 1,
          "missing or duplicate USER CODE markers: " + label)
    a = source.index(begin) + len(begin)
    b = source.index(end)
    check(a < b, "reversed USER CODE markers: " + label)
    return source[a:b]


def verify():
    main = read("Core/Src/main.c")
    for label, statement in (
        ("Includes", '#include "m10_eth_bringup.h"'),
        ("Includes", '#include "m10_eth_protocol.h"'),
        ("SysInit", "M10_ETH_ConfigMPU();"),
        ("MACADDRESS", "memcpy(MACAddr, m10_eth_mac, sizeof(MACAddr));"),
        ("2", "Steering_QuarantineParkPins();"),
        ("2", "Steering_DebugRetainWatchSymbols();"),
        ("2", "M10_ETH_Init(&heth);"),
        ("WHILE", "M10_ETH_Poll();"),
    ):
        check(statement in user_zone(main, label), "lost USER CODE: " + statement)
    for statement in (
        "M10_ETH_ConfigMPU();",
        "memcpy(MACAddr, m10_eth_mac, sizeof(MACAddr));",
        "Steering_DebugRetainWatchSymbols();",
        "M10_ETH_Init(&heth);",
        "M10_ETH_Poll();",
    ):
        check(main.count(statement) == 1, "missing/duplicated call: " + statement)
    check(main.index("M10_ETH_ConfigMPU();") < main.index("MX_ETH_Init();"),
          "MPU must precede ETH initialization")
    check(main.index("memcpy(MACAddr, m10_eth_mac, sizeof(MACAddr));") <
          main.index("if (HAL_ETH_Init(&heth) != HAL_OK)"),
          "MAC override must precede HAL ETH initialization")
    park_zone = main.index("/* USER CODE BEGIN 2 */")
    check(main.index("Steering_QuarantineParkPins();", park_zone) <
          main.index("if (HAL_TIM_PWM_Start(&htim12"),
          "M9 parking must happen before steering PWM starts")
    check("STEER_SAFETY_INCIDENT_LOCKOUT" in main,
          "M9 steering safety lockout definition missing")

    ioc = read("control_motor.ioc").splitlines()
    for setting in (
        "ProjectManager.KeepUserCode=true",
        "ProjectManager.BackupPrevious=true",
        "ProjectManager.DeletePrevious=false",
        "ProjectManager.LastFirmware=false",
        "ProjectManager.FirmwarePackage=STM32Cube FW_F7 V1.17.4",
        "ETH.MediaInterface=HAL_ETH_RMII_MODE",
        "ETH.PhyAddress=0",
    ):
        check(setting in ioc, "unexpected IOC setting: " + setting)
    # M11 preserves the M9/M10 AS5600 timing; CubeMX must not recalculate it.
    for bus in (1, 2):
        for setting in (
            f"I2C{bus}.I2C_Speed_Mode=I2C_Standard",
            f"I2C{bus}.Timing=0xB0420F13",
            f"RCC.I2C{bus}Freq_Value=48000000",
        ):
            key = setting.split("=", 1)[0] + "="
            check([line for line in ioc if line.startswith(key)] == [setting],
                  "unexpected or duplicate legacy I2C setting: " + setting)
        assignments = re.findall(rf"\bhi2c{bus}\.Init\.Timing\s*=\s*([^;]+);", main)
        check(assignments == ["0xB0420F13"],
              f"I2C{bus} source timing changed or duplicated: {assignments}")

    # USART3 was user-owned; regeneration drops externs outside USER CODE.
    irq = read("Core/Src/stm32f7xx_it.c")
    check("extern UART_HandleTypeDef huart3;" in user_zone(irq, "EV"),
          "lost USART3 external declaration in USER CODE EV")
    check(irq.count("extern UART_HandleTypeDef huart3;") == 1 and
          "HAL_UART_IRQHandler(&huart3);" in user_zone(irq, "1"),
          "lost or duplicated legacy USART3 handler/declaration")

    # M11 USART2 HMI: preserve the configured pinout and low-priority IT TX.
    for setting in (
        "PD5.Signal=USART2_TX",
        "PD6.Signal=USART2_RX",
        "PD5.Mode=Asynchronous",
        "PD6.Mode=Asynchronous",
        "RCC.USART2Freq_Value=48000000",
        r"NVIC.USART2_IRQn=true\:15\:0\:true\:false\:true\:true\:true\:true",
    ):
        key = setting.split("=", 1)[0] + "="
        check([line for line in ioc if line.startswith(key)] == [setting],
              "unexpected or duplicate USART2 IOC setting: " + setting)
    for statement in (
        "huart2.Init.BaudRate = 115200;",
        "huart2.Init.WordLength = UART_WORDLENGTH_8B;",
        "huart2.Init.StopBits = UART_STOPBITS_1;",
        "huart2.Init.Parity = UART_PARITY_NONE;",
        "huart2.Init.Mode = UART_MODE_TX_RX;",
        "huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;",
        "huart2.Init.OverSampling = UART_OVERSAMPLING_16;",
        "MX_USART2_UART_Init();",
    ):
        check(main.count(statement) == 1, "USART2 init changed: " + statement)
    msp = read("Core/Src/stm32f7xx_hal_msp.c")
    for statement in (
        "PeriphClkInitStruct.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;",
        "GPIO_InitStruct.Pin = TX_manhinh_Pin|RX_manhinh_Pin;",
        "GPIO_InitStruct.Alternate = GPIO_AF7_USART2;",
        "HAL_NVIC_SetPriority(USART2_IRQn, 15, 0);",
        "HAL_NVIC_EnableIRQ(USART2_IRQn);",
    ):
        check(msp.count(statement) == 1, "USART2 MSP changed: " + statement)
    check("HAL_UART_IRQHandler(&huart2);" in irq and
          irq.count("void USART2_IRQHandler(void)") == 1,
          "missing or duplicate USART2 IRQ handler")
    header = read("Core/Inc/main.h")
    for definition in ("#define TX_manhinh_Pin GPIO_PIN_5",
                       "#define RX_manhinh_Pin GPIO_PIN_6",
                       "#define TX_manhinh_GPIO_Port GPIOD",
                       "#define RX_manhinh_GPIO_Port GPIOD"):
        check(definition in header, "USART2 pin changed: " + definition)

    for module in ("m10_eth_bringup", "m10_eth_protocol"):
        for folder, suffix in (("Services/Src/", ".c"), ("Services/Inc/", ".h")):
            check((R / (folder + module + suffix)).is_file(),
                  "missing user-owned M10 module: " + folder + module + suffix)
        for folder, suffix in (("Core/Src/", ".c"), ("Core/Inc/", ".h")):
            check(not (R / (folder + module + suffix)).exists(),
                  "duplicate file in generator-managed Core: " + module + suffix)

    flash = read("STM32F767ZITX_FLASH.ld")
    preserved = read("config/M10_FLASH_LINKER_BASELINE.ld")
    check(flash == preserved,
          "linker changed; compare against config/M10_FLASH_LINKER_BASELINE.ld")
    for item in ("ORIGIN = 0x2007C000", "LENGTH = 16K",
                 "KEEP(*(.RxDecripSection))", "KEEP(*(.TxDecripSection))",
                 "KEEP(*(.m10_eth_dma))", "} >ETHRAM"):
        check(item in flash, "missing SRAM2 DMA mapping: " + item)
    project = read(".cproject")
    root = ET.fromstring(project)
    for name in ("Debug", "Release"):
        configs = root.findall(f".//configuration[@name='{name}']")
        check(len(configs) == 1, "missing or duplicate configuration: " + name)
        config = configs[0]
        entries = config.findall("./sourceEntries/entry[@kind='sourcePath'][@name='Services']")
        check(len(entries) == 1 and not entries[0].get("excluding"),
              name + " missing Services source path or has exclusions")
        check(config.find(".//listOptionValue[@value='../Services/Inc']") is not None,
              name + " missing Services include path")
    check("STM32F767ZITX_FLASH.ld" in project,
          "CubeIDE might not be using the expected FLASH linker")
    print("PASS: CubeMX-safe M10 code, MAC/MPU, M9 safety hook, legacy I2C IOC/source, USART3/USART2, Debug/Release Services and linker")


if __name__ == "__main__":
    try:
        verify()
    except (OSError, RuntimeError, ET.ParseError) as exc:
        print(exc, file=sys.stderr)
        sys.exit(1)
