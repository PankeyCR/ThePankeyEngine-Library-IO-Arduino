#pragma once

#include "DebounceInput.hpp"
#include "IP.hpp"
#include "ByteArray.hpp"
#include "to_CharArray_ByteArray.hpp"

#if defined(pankey_Log) && (defined(InputBroadcast_Log) || defined(pankey_Global_Log) || defined(pankey_Library_IO_Arduino_Log))
	#include "Logger_status.hpp"
	#define InputBroadcastLog(status,method,mns) pankey_Log(status,"InputBroadcast",method,mns)
#else
	#define InputBroadcastLog(status,method,mns)
#endif

namespace pankey{

	namespace Library{

		namespace IO{

			namespace Arduino{

				template<class P, class A>
				void InputBroadcast(A& a_app, int a_interrupt, DebounceInput& a_input){
					auto& i_runtime = a_app.getRuntime();
					auto& i_red = i_runtime.template get<P>();

					pankey::Type::Array::ByteArray i_array = toByteArray(pankey::Type::Array::CharArray("Input ") + pankey::Type::Array::CharArray(a_interrupt) + pankey::Type::Array::CharArray(" ") + pankey::Type::Array::CharArray(a_input.state));
					i_red.instantSend(i_array);
				}

			}

		}

	}

}