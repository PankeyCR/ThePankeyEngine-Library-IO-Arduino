#pragma once

#if defined(pankey_Log) && (defined(DigitalOutput_Log) || defined(pankey_Global_Log) || defined(pankey_ArduinoIO_Log))
	#include "Logger_status.hpp"
	#define DigitalOutputLog(status,method,mns) pankey_Log(status,"DigitalOutput",method,mns)
#else
	#define DigitalOutputLog(status,method,mns)
#endif

namespace pankey{

	namespace Library{

		namespace IO{

			namespace Arduino{
		
				class DigitalOutput {
					public:
						DigitalOutput(){}
						DigitalOutput(const DigitalOutput& a_digital_output){
							m_pin = a_digital_output.m_pin;
							m_state = a_digital_output.m_state;
							m_inverted = a_digital_output.m_inverted;
						}
						DigitalOutput(int a_pin, bool a_state, bool a_inverted){
							m_pin = a_pin;
							m_state = a_state;
							m_inverted = a_inverted;
						}
						
						virtual ~DigitalOutput(){}

						void initialize() {
							pinMode(m_pin, OUTPUT);
							write(m_state);
						}

						// ---------- Immediate ----------

						void high() {
							write(true);
						}

						void low() {
							write(false);
						}

						void toggle() {
							write(!m_state);
						}

						bool getState() const {
							return m_state;
						}

						void write(bool a_value) {
							m_state = a_value;

							bool a_physical = m_inverted ? !m_state : m_state;

							digitalWrite( m_pin, a_physical ? HIGH : LOW );
						}
						
						void operator=(const DigitalOutput& a_digital_output){
							m_pin = a_digital_output.m_pin;
							m_state = a_digital_output.m_state;
							m_inverted = a_digital_output.m_inverted;
						}
						
						bool operator==(const DigitalOutput& a_digital_output){
							return 	m_pin == a_digital_output.m_pin &&
									m_state == a_digital_output.m_state &&
									m_inverted == a_digital_output.m_inverted;
						}
						
						bool operator!=(const DigitalOutput& a_digital_output){
							return 	m_pin != a_digital_output.m_pin ||
									m_state != a_digital_output.m_state ||
									m_inverted != a_digital_output.m_inverted;
						}

					private:
						int m_pin = -1;
						bool m_state = false;
						bool m_inverted = false;
				};

			}

		}

	}

}