#include "nsl_io.hpp"
#include "nsl_string.hpp"
#include "nsl_types.hpp"
#include <unistd.h>

namespace nsl {
    namespace io_detail {
	void write_argument(const io::NSL_CONSOLE_TYPE console_type, const nsl::string &string){
	    switch(console_type){
		default:
		case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_OUTPUT:
		    write(STDOUT_FILENO, string.data(), string.length());
		    break;

		case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_INPUT:
		    write(STDIN_FILENO, string.data(), string.length());
		    break;

		case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_ERROR:
		    write(STDERR_FILENO, string.data(), string.length());
		    break;
	    }

	    return;
	}
	
	void write_argument(const io::NSL_CONSOLE_TYPE console_type, const char *string){
	    nsl::string nsl_string(string);
	    write_argument(console_type, nsl_string);

	    return;
	}

	void write_argument(const io::NSL_CONSOLE_TYPE console_type, const nsl::types::u32 &u32){
	    constexpr nsl::types::u32 buffer_size = 10;
	    char buffer[buffer_size] = {};
	    nsl::types::u32 index = buffer_size, number = u32;

	    do{
		--index;
		buffer[index] = static_cast<char>('0' + number % 10);
		number /= 10;
	    }while (number != 0);

	    switch(console_type){
		default:
		case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_OUTPUT:
		    write(STDOUT_FILENO, &buffer[index], buffer_size - index);
		    break;

		case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_INPUT:
		    write(STDIN_FILENO, &buffer[index], buffer_size - index);
		    break;

		case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_ERROR:
		    write(STDERR_FILENO, &buffer[index], buffer_size - index);
		    break;
	    }

	    return;
	}

	void write_argument(const io::NSL_CONSOLE_TYPE console_type, const nsl::types::s32 &s32){
	    nsl::types::u32 magnitude = static_cast<nsl::types::u32>(s32);

	    if(s32 < 0){
		switch(console_type){
		    default:
		    case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_OUTPUT:
			write(STDOUT_FILENO, "-", 1);
			break;

		    case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_INPUT:
			write(STDIN_FILENO, "-", 1);
			break;

		    case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_ERROR:
			write(STDERR_FILENO, "-", 1);
			break;
		}
		magnitude = 0u - magnitude;
	    }

	    write_argument(console_type, magnitude);
	    return;
	}
	
	void write_argument(const io::NSL_CONSOLE_TYPE console_type, const bool value){
	    switch(console_type){
		default:
		case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_OUTPUT:
		    if(value == true)
			write(STDOUT_FILENO, "true\n", 5);
		    else
			write(STDOUT_FILENO, "false\n", 6);

		    break;

		case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_INPUT:
		    if(value == true)
			write(STDIN_FILENO, "true\n", 5);
		    else
			write(STDIN_FILENO, "false\n", 6);
		    break;

		case io::NSL_CONSOLE_TYPE::NSL_CONSOLE_TYPE_ERROR:
		    if(value == true)
			write(STDERR_FILENO, "true\n", 5);
		    else
			write(STDERR_FILENO, "false\n", 6);
		    break;
	    }

	    return;
	}
    }
}
