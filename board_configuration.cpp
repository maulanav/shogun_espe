#include "pch.h"

static void setInjectorPins() {
    engineConfiguration->injectionPins[0] = Gpio::D8;   // INJ1
    engineConfiguration->injectionPins[1] = Gpio::B15;  // INJ2
}

static void setIgnitionPins() {
    engineConfiguration->ignitionPins[0] = Gpio::E15;  // IGN1
}

static void setTriggerAndSpeedPins() {
    engineConfiguration->triggerInputPins[0] = Gpio::D3; // CKP
    engineConfiguration->triggerInputPins[1] = Gpio::Unassigned;
    engineConfiguration->vehicleSpeedSensorInputPin = Gpio::D4; // SPD
}

static void setAuxOutputs() {
    engineConfiguration->fuelPumpPin = Gpio::C8;          // FUELPUMP
    engineConfiguration->mainRelayPin = Gpio::E8;         // MAIN_RELAY
    engineConfiguration->idle.solenoidPin = Gpio::B13;    // IDLE
}

static void setSpi3AndSdCard() {
    engineConfiguration->is_enabled_spi_3 = true;
    engineConfiguration->spi3sckPin = Gpio::C10;
    engineConfiguration->spi3misoPin = Gpio::C11;
    engineConfiguration->spi3mosiPin = Gpio::C12;

    engineConfiguration->sdCardCsPin = Gpio::D2;
    engineConfiguration->isSdCardEnabled = true;
}

static void setAnalogAndDividerDefaults() {
    engineConfiguration->adcVcc = 3.3f;
    engineConfiguration->analogInputDividerCoefficient = 1.56f;
    engineConfiguration->vbattDividerCoeff = (6.34f + 1.0f) / 1.0f;

    engineConfiguration->map.sensor.hwChannel = EFI_ADC_0;     // PA0
    engineConfiguration->clt.adcChannel = EFI_ADC_4;           // PA4 (EOT)
    engineConfiguration->iat.adcChannel = EFI_ADC_5;           // PA5
    engineConfiguration->vbattAdcChannel = EFI_ADC_2;        // PA2
    engineConfiguration->tps1_1AdcChannel = EFI_ADC_3;       // PA3
    engineConfiguration->afr.hwChannel = EFI_ADC_1;          // PA1 (O2)
}

static void customBoardDefaultConfiguration() {
    setInjectorPins();
    setIgnitionPins();
    setTriggerAndSpeedPins();
    setAuxOutputs();
    setSpi3AndSdCard();
    setAnalogAndDividerDefaults();
}

void setup_custom_board_overrides() {
    custom_board_DefaultConfiguration = customBoardDefaultConfiguration;
}
