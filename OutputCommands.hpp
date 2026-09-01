#pragma once

#include "ByteArray.hpp"
#include "ArrayPointerHelper.hpp"
#include "CharArrayHelper.hpp"

#if defined(pankey_Log) && (defined(OutputCommands_Log) || defined(pankey_Global_Log) || defined(pankey_Library_IO_Arduino_Log))
	#include "Logger_status.hpp"
	#define OutputCommandsLog(status,method,mns) pankey_Log(status,"OutputCommands",method,mns)
#else
	#define OutputCommandsLog(status,method,mns)
#endif

namespace pankey{

	namespace Library{

		namespace IO{

			namespace Arduino{

				template<class A>
				void OutputCommands(A& a_app, const Base::ByteArray& a_ip, int a_port, const Base::ByteArray& a_message){
					CharArray i_ip = getIP(a_ip);
					CharArray i_message = toCharArray(a_message);
					// println(i_ip);
					// println(i_message);
					
					auto i_split = split(i_message, ' ');
					
					if(i_split.length() == 1){
						CharArray i_command_1 = i_split.get(0);
						println(i_command_1);
					}
					
					if(i_split.length() == 2){
						CharArray i_command_1 = i_split.get(0);
						CharArray i_command_2 = i_split.get(1);
						println(i_command_1);
						println(i_command_2);
					}
				}

			}

		}

	}

}