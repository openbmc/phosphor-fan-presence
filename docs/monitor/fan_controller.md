# fan_controller

## description

An optional object in a `fans` list item to provide information for configuring
a fan controller driver (e.g. binds/undinds).

## bus_address

The bus and address number for the fan controller driver. Can use the
`${chassis}` placeholder to substitute for the chassis number or the `${node}`
placeholder to substitute for the chassis number minus one.

## driver_name

The name of the fan controller driver (e.g. ekra2l1). Can use the `${chassis}`
placeholder to substitute for the chassis number or the `${node}` placeholder to
substitute for the chassis number minus one.

## bind_delay_ms

The amount of time to wait in milliseconds before binding the fan controller
driver.

## example

```json
"fans": [
    {
        "type": "systemFan",
        "inventory": "/system/chassis${chassis}/motherboard/fan0",
        "short_name": "chassis${chassis}_fan0",
        "pretty_name": "Node ${node} Fan 0",
        "presence_gpio": "presence-fan0-chassis${chassis}",
        "presence_gpio_polarity": "Low",
        "presence_tach_redundancy": true,
        "fan_controller": {
            "bus_address": "${chassis}75-0020",
            "driver_name": "ekra2l1",
            "bind_delay_ms": 1000
        }
    },
    ...
],
```
