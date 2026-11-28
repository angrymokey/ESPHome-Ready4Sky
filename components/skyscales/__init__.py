import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import (
    ready4sky,
    sensor,
)
from esphome.const import (
    CONF_ID,
    CONF_MAC_ADDRESS,
    CONF_MODEL,
    CONF_SIGNAL_STRENGTH,
    CONF_WEIGHT,
    DEVICE_CLASS_SIGNAL_STRENGTH,
    DEVICE_CLASS_WEIGHT,
    ENTITY_CATEGORY_DIAGNOSTIC,
    ICON_BLUETOOTH,
    STATE_CLASS_MEASUREMENT,
    UNIT_DECIBEL_MILLIWATT,
)

CODEOWNERS = ["@angrymokey"]
DEPENDENCIES = ["ready4sky"]
AUTO_LOAD = ["sensor"]

skyscales_ns = cg.esphome_ns.namespace("skyscales")
SkyScales = skyscales_ns.class_("SkyScales", cg.Component, ready4sky.R4SDriver)

MODEL_TYPE = {
    "RS-741S-E": 1,
    "RS-741S": 1,
}

MULTI_CONF = 5
CONF_INFORM = "informing"
UNIT_GRAMS = "g"

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(SkyScales),
            cv.Required(CONF_MAC_ADDRESS): cv.mac_address,
            cv.Required(CONF_MODEL): cv.string,
            cv.Required(CONF_INFORM): cv.All(
                cv.Schema(
                    {
                        cv.Required(CONF_WEIGHT): sensor.sensor_schema(
                            accuracy_decimals=0,
                            device_class=DEVICE_CLASS_WEIGHT,
                            icon="mdi:scale",
                            state_class=STATE_CLASS_MEASUREMENT,
                            unit_of_measurement=UNIT_GRAMS,
                        ),
                        cv.Optional(CONF_SIGNAL_STRENGTH): sensor.sensor_schema(
                            accuracy_decimals=0,
                            device_class=DEVICE_CLASS_SIGNAL_STRENGTH,
                            entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
                            icon=ICON_BLUETOOTH,
                            state_class=STATE_CLASS_MEASUREMENT,
                            unit_of_measurement=UNIT_DECIBEL_MILLIWATT,
                        ),
                    }
                ),
            ),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
    .extend(ready4sky.READY4SKY_DEVICE_SCHEMA)
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await ready4sky.register_r4s_driver(var, config)
    cg.add(var.set_address(config[CONF_MAC_ADDRESS].as_hex))
    cg.add(var.set_model(config[CONF_MODEL]))
    cg.add(var.set_type(cv.enum(MODEL_TYPE)(config[CONF_MODEL])))

    params = config[CONF_INFORM]
    if CONF_WEIGHT in params:
        sens = await sensor.new_sensor(params[CONF_WEIGHT])
        cg.add(var.set_weight(sens))
    if CONF_SIGNAL_STRENGTH in params:
        sens = await sensor.new_sensor(params[CONF_SIGNAL_STRENGTH])
        cg.add(var.set_signal_strength(sens))
