#include "pch.h"
#include "board_overrides.h"

void setupBoardHardwareTestOverrides();

Gpio getCommsLedPin() {
	return Gpio::Unassigned;
}

Gpio getRunningLedPin() {
	return Gpio::Unassigned;
}

Gpio getWarningLedPin() {
	return Gpio::Unassigned;
}

// board-specific configuration setup
static void customBoardDefaultConfiguration() {
	// Staged fuel injectors (MCU_INJ1 = PD8, MCU_INJ2 = PB15)
	engineConfiguration->injectionPins[0] = Gpio::D8;
	engineConfiguration->injectionPins[1] = Gpio::B15;

	// Ignition (MCU_IGN1 = PE15)
	engineConfiguration->ignitionPins[0] = Gpio::E15;

	// Trigger / Speed (MCU_CKP = PD3, MCU_SPD = PD4)
	engineConfiguration->triggerInputPins[0] = Gpio::D3;
	engineConfiguration->triggerInputPins[1] = Gpio::D4;

	// Core outputs (MCU_FUELPUMP = PC8, MCU_MAIN_RELAY = PE8, MCU_IDLE = PB13)
	engineConfiguration->fuelPumpPin = Gpio::C8;
	engineConfiguration->mainRelayPin = Gpio::E8;
	engineConfiguration->idle.solenoidPin = Gpio::B13;

	// SPI3 (PC10/PC11/PC12) & SD_CS (PD2)
	engineConfiguration->is_enabled_spi_3 = true;
	engineConfiguration->spi3sckPin = Gpio::C10;
	engineConfiguration->spi3misoPin = Gpio::C11;
	engineConfiguration->spi3mosiPin = Gpio::C12;
	engineConfiguration->sdCardCsPin = Gpio::D2;
	engineConfiguration->isSdCardEnabled = true;

	// Analog inputs (ADC1: PA0=MAP, PA1=O2, PA2=VBATT, PA3=TPS, PA4=EOT, PA5=IAT)
	engineConfiguration->map.sensor.hwChannel = EFI_ADC_0;
	engineConfiguration->afr.hwChannel = EFI_ADC_1;
	engineConfiguration->vbattAdcChannel = EFI_ADC_2;
	engineConfiguration->tps1_1AdcChannel = EFI_ADC_3;
	engineConfiguration->clt.adcChannel = EFI_ADC_4;
	engineConfiguration->iat.adcChannel = EFI_ADC_5;

	// Reference & bias (sesuaikan dengan divider fisik di skematik!)
	engineConfiguration->adcVcc = 3.3f;
	engineConfiguration->clt.config.bias_resistor = 2490;
	engineConfiguration->iat.config.bias_resistor = 2490;
}

void setup_custom_board_overrides() {
	setupBoardHardwareTestOverrides();
	customBoardDefaultConfiguration();
}
