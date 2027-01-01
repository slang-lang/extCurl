
#ifndef Extensions_Curl_CurlSetOptInt_h
#define Extensions_Curl_CurlSetOptInt_h


// Library include

// Project includes
#include <Core/Designtime/BuildInTypes/Int32Type.h>
#include <Core/Extensions/ExtensionMethod.h>
#include <Core/Runtime/BuildInTypes/Int32Type.h>
#include <Core/Runtime/BuildInTypes/StringType.h>
#include "Types.h"

// Forward declarations

// Namespace declarations
using namespace Slang;


namespace Curl {


class CurlSetOptInt : public Extensions::ExtensionMethod
{
public:
	CurlSetOptInt()
	: ExtensionMethod(0, "curl_set_opt_int", Designtime::VoidType::TYPENAME, Mutability::Modify)
	{
		ParameterList params;
		params.push_back(Parameter::CreateDesigntime("handle", Designtime::Int32Type::TYPENAME));
		params.push_back(Parameter::CreateDesigntime("option", Designtime::Int32Type::TYPENAME));
		params.push_back(Parameter::CreateDesigntime("value", Designtime::Int32Type::TYPENAME));

		setSignature(params);
	}


	Runtime::ControlFlow::E execute( const ParameterList& params, Runtime::Object* /*result*/ )
	{
		auto it = params.cbegin();
		auto paramHandle = (*it++).value().toInt();
		auto paramOption = (*it++).value().toInt();
		auto paramValue = (*it++).value().toInt();

		auto* request = getRequest( paramHandle );
		if ( request != nullptr ) {
			auto option = static_cast<CURLoption>( paramOption );

			// curl reads the value with the exact type of the option, all other options expect pointers
			if ( paramOption >= 0 && paramOption < CURLOPTTYPE_OBJECTPOINT ) {
				curl_easy_setopt( request->Handle, option, static_cast<long>( paramValue ) );
			}
			else if ( paramOption >= CURLOPTTYPE_OFF_T && paramOption < CURLOPTTYPE_OFF_T + 10000 ) {
				curl_easy_setopt( request->Handle, option, static_cast<curl_off_t>( paramValue ) );
			}
		}

		return Runtime::ControlFlow::Normal;
	}
};


}


#endif
