
#ifndef Extensions_Curl_CurlSetOptStr_h
#define Extensions_Curl_CurlSetOptStr_h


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


class CurlSetOptStr : public Extensions::ExtensionMethod
{
public:
	CurlSetOptStr()
	: ExtensionMethod(0, "curl_set_opt_str", Designtime::VoidType::TYPENAME, Mutability::Modify)
	{
		ParameterList params;
		params.push_back(Parameter::CreateDesigntime("handle", Designtime::Int32Type::TYPENAME));
		params.push_back(Parameter::CreateDesigntime("option", Designtime::Int32Type::TYPENAME));
		params.push_back(Parameter::CreateDesigntime("value", Designtime::StringType::TYPENAME));

		setSignature(params);
	}


	Runtime::ControlFlow::E execute( const ParameterList& params, Runtime::Object* /*result*/ )
	{
		auto it = params.cbegin();
		auto paramHandle = (*it++).value().toInt();
		auto paramOption = (*it++).value().toInt();
		auto paramValue = (*it++).value().toStdString();

		auto* request = getRequest( paramHandle );
		if ( request != nullptr ) {
			auto option = static_cast<CURLoption>( paramOption );

			if ( option == CURLOPT_POSTFIELDS || option == CURLOPT_COPYPOSTFIELDS ) {
				// curl does not copy CURLOPT_POSTFIELDS, but our value is gone after this call
				curl_easy_setopt( request->Handle, CURLOPT_POSTFIELDSIZE, static_cast<long>( paramValue.size() ) );
				curl_easy_setopt( request->Handle, CURLOPT_COPYPOSTFIELDS, paramValue.c_str() );
			}
			else if ( isStringOption( option ) ) {
				curl_easy_setopt( request->Handle, option, paramValue.c_str() );
			}
		}

		return Runtime::ControlFlow::Normal;
	}

private:
	// all other options expect a different kind of pointer or a number
	static bool isStringOption( CURLoption option ) {
#if LIBCURL_VERSION_NUM >= 0x074900
		const auto* info = curl_easy_option_by_id( option );

		return info != nullptr && info->type == CURLOT_STRING;
#else
		return option >= CURLOPTTYPE_OBJECTPOINT && option < CURLOPTTYPE_FUNCTIONPOINT;
#endif
	}
};


}


#endif
