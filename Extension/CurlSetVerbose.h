
#ifndef Extensions_Curl_CurlSetVerbose_h
#define Extensions_Curl_CurlSetVerbose_h


// Library include

// Project includes
#include <Core/Designtime/BuildInTypes/BoolType.h>
#include <Core/Designtime/BuildInTypes/Int32Type.h>
#include <Core/Extensions/ExtensionMethod.h>
#include <Core/Runtime/BuildInTypes/Int32Type.h>
#include <Core/Runtime/BuildInTypes/StringType.h>
#include "Types.h"

// Forward declarations

// Namespace declarations
using namespace Slang;


namespace Curl {


class CurlSetVerbose: public Extensions::ExtensionMethod
{
public:
	CurlSetVerbose()
	: ExtensionMethod(0, "curl_set_verbose", Designtime::VoidType::TYPENAME, Mutability::Modify)
	{
		ParameterList params;
		params.push_back(Parameter::CreateDesigntime("handle", Designtime::Int32Type::TYPENAME));
		params.push_back(Parameter::CreateDesigntime("verbose", Designtime::BoolType::TYPENAME));

		setSignature(params);
	}


	Runtime::ControlFlow::E execute( const ParameterList& params, Runtime::Object* /*result*/ )
	{
		auto it = params.cbegin();
		auto paramHandle = (*it++).value().toInt();
		auto paramVerbose = (*it++).value().toBool();

		auto* request = getRequest( paramHandle );
		if ( request != nullptr ) {
			//curl_easy_setopt( request->Handle, CURLOPT_HEADER, paramVerbose );
			curl_easy_setopt( request->Handle, CURLOPT_VERBOSE, paramVerbose ? 1L : 0L );
			//curl_easy_setopt( request->Handle, CURLOPT_WRITEHEADER, paramVerbose );
		}

		return Runtime::ControlFlow::Normal;
	}
};


}


#endif
