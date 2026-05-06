# Tuya Daemon

This is a daemon program, which connects to Tuya Cloud and periodically sends system information.

## Dependencies

- Tuya IoT Core SDK (Shared libraries)

## Information sent to cloud

1. Memory information
    * Total RAM
    * Free RAM
2. System uptime
3. Network interfaces
    * Interface name
    * IP address
    * Netmask
    * Transmitted data amount
    * Received data amount
4. CPU usage

## Logging

Program messages are to be logged using Syslog

## Run the project (TBD)

```sh
make
./tuya-daemon <device_id> <device_secret> <product_id> (OPTIONAL)<daemon>
```