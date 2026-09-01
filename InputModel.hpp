#pragma once

#include "TemplateSavableAppState.hpp"
#include "TPC.hpp"
#include "Input.hpp"
#include "DebounceInput.hpp"

#if defined(pankey_Log) && (defined(InputModel_Log) || defined(pankey_Global_Log) || defined(pankey_Library_IO_Arduino_Log))
	#include "Logger_status.hpp"
	#define InputModelLog(status,method,mns) pankey_Log(status,"InputModel",method,mns)
#else
	#define InputModelLog(status,method,mns)
#endif

namespace pankey{

	namespace Library{

		namespace IO{

			namespace Arduino{

				struct InputModel{
					template<typename P, typename A>
					using BASESTATE_TYPE = pankey::Runtime::Policy::TemplateSavableAppState<P, A>;

					using STATE_TYPE = IO::Input<DebounceInput>;
					
					using INITIALIZEMODEL_TYPE = InputModel;
					using UPDATEMODEL_TYPE = InputModel;

					using WRITEMODEL_TYPE = InputModel;
					using EXPORTER_TYPE = InputModel;

					using READMODEL_TYPE = InputModel;
					using IMPORTER_TYPE = InputModel;
				};

				template<class S, class A>
				void initializeState(InputModel a_model, S& a_state, A& a_app){
					InputModelLog(pankey_Log_StartMethod, "initializeState", "");
					InputModelLog(pankey_Log_EndMethod, "initializeState", "");
				}

				template<class S, class A, class... Args>
				void updateState(InputModel a_model, S& a_state, A& a_app){
					InputModelLog(pankey_Log_StartMethod, "updateState", "");
					InputModelLog(pankey_Log_Statement, "updateState", "input length:");
					InputModelLog(pankey_Log_Statement, "updateState", a_state.m_inputs.length());
					pankey::Utility::Base::TPC& i_tcp = a_app.getData().template get<pankey::Utility::Base::TPC>();
					float i_time = i_tcp.tpc();

					for(int x = 0; x < a_state.m_inputs.length(); x++){
						int* f_interrupt = a_state.m_inputs.getKeyPointerByIndex(x);
						auto* f_input = a_state.m_inputs.getValuePointerByIndex(x);
						if(f_interrupt == nullptr || f_input == nullptr){
							InputModelLog(pankey_Log_Statement, "initializeState", "f_input == nullptr");
							continue;
						}
						
						bool i_action = pankey::Type::Invoke::invoke<int,bool,typename S::INPUT_TYPE&,long>(a_state.m_action, *f_interrupt, *f_input, i_time);
						InputModelLog(pankey_Log_Statement, "updateState", "Action State:");
						InputModelLog(pankey_Log_Statement, "updateState", i_action);
						
						if(i_action){
							auto& i_events = a_app.getEvents();
							i_events.template runEvent<InputModel,A&,int,typename S::INPUT_TYPE&>(a_app, *f_interrupt, *f_input);
							InputModelLog(pankey_Log_Statement, "updateState", "just invoke");
						}
					}
					InputModelLog(pankey_Log_EndMethod, "updateState", "");
				}

				template<class S, class A, class E>
				void writeState(InputModel a_model, S& a_state, A& a_ip, E& a_exporter){

				}

				template<class S, class A, class I>
				void readState(InputModel a_model, S& a_state, A& a_ip, I& a_importer){

				}

			}

		}

	}

}