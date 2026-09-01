#pragma once

#include "TemplateSavableAppState.hpp"
#include "Output.hpp"
#include "DigitalOutput.hpp"

#if defined(pankey_Log) && (defined(OutputModel_Log) || defined(pankey_Global_Log) || defined(pankey_Library_IO_Arduino_Log))
	#include "Logger_status.hpp"
	#define OutputModelLog(status,method,mns) pankey_Log(status,"OutputModel",method,mns)
#else
	#define OutputModelLog(status,method,mns)
#endif

namespace pankey{

	namespace Library{

		namespace IO{

			namespace Arduino{

				struct OutputModel{
					template<typename P, typename A>
					using BASESTATE_TYPE = pankey::Runtime::Policy::TemplateSavableAppState<P, A>;

					using STATE_TYPE = IO::Output<DigitalOutput>;
					
					using INITIALIZEMODEL_TYPE = OutputModel;
					using UPDATEMODEL_TYPE = OutputModel;

					using WRITEMODEL_TYPE = OutputModel;
					using EXPORTER_TYPE = OutputModel;

					using READMODEL_TYPE = OutputModel;
					using IMPORTER_TYPE = OutputModel;
				};

				template<class S, class A>
				void initializeState(OutputModel a_model, S& a_state, A& a_app){
					OutputModelLog(pankey_Log_StartMethod, "initializeState", "");
					OutputModelLog(pankey_Log_EndMethod, "initializeState", "");
				}

				template<class S, class A, class... Args>
				void updateState(OutputModel a_model, S& a_state, A& a_app){
					OutputModelLog(pankey_Log_StartMethod, "updateState", "");
					// OutputModelLog(pankey_Log_Statement, "updateState", "input length:");
					// OutputModelLog(pankey_Log_Statement, "updateState", a_state.m_outputs.length());
					// for(int x = 0; x < a_state.m_outputs.length(); x++){
					// 	int* f_interrupt = a_state.m_outputs.getKeyPointerByIndex(x);
					// 	auto* f_input = a_state.m_outputs.getValuePointerByIndex(x);
					// 	if(f_interrupt == nullptr || f_input == nullptr){
					// 		OutputModelLog(pankey_Log_Statement, "initializeState", "f_input == nullptr");
					// 		continue;
					// 	}
					// }
					OutputModelLog(pankey_Log_EndMethod, "updateState", "");
				}

				template<class S, class A, class E>
				void writeState(OutputModel a_model, S& a_state, A& a_ip, E& a_exporter){

				}

				template<class S, class A, class I>
				void readState(OutputModel a_model, S& a_state, A& a_ip, I& a_importer){

				}

			}

		}

	}

}