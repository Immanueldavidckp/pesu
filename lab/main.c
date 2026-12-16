READ

import BAC0
import asyncio

async def demo():
    bacnet = BAC0.start()

    try:
        print("Discovering BACnet devices...\n")

        await bacnet._discover(global_broadcast=True)

        await asyncio.sleep(5)

        discovered = bacnet.discoveredDevices

        print("Discovered Devices:\n")

        if not discovered:
            print("No BACnet devices found")
            return

        for device_id, device_info in discovered.items():
            print(f"Device ID: {device_id}")
            print(f"Device Info: {device_info}")
            print("-------------------------")

    finally:
        await bacnet._disconnect()


asyncio.run(demo())




#########################################################################################################




WRITE



import asyncio
import BAC0

#LOCAL_IP = "192.168.100.148/24"       # Pi interface (eth0)
RELAY_IP = "192.168.100.1:47808"       # Set the relay's IP
CHANNEL = 1                            # Change for CH2, CH3
STATE = "active"                       # "active" = ON, "inactive" = OFF
PRIORITY = 8

CHANNEL1 = 2
STATE1 = "active"                      # Change for CH2, CH3


async def main():
    #bacnet = BAC0.start(ip=LOCAL_IP)
    bacnet = BAC0.start()

    try:
        await bacnet._write(
            f"{RELAY_IP} binaryOutput {CHANNEL} presentValue {STATE} - {PRIORITY}"
        )

        await bacnet._write(
            f"{RELAY_IP} binaryOutput {CHANNEL1} presentValue {STATE1} - {PRIORITY}"
        )

        value = await bacnet.read(
            f"{RELAY_IP} binaryOutput {CHANNEL} presentValue"
        )

        print(f"Relay CH{CHANNEL} -> {value}")

    finally:
        await bacnet._disconnect()


asyncio.run(main())