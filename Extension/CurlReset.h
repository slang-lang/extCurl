
#ifndef Extensions_Curl_CurlReset_h
#define Extensions_Curl_CurlReset_h


// Library include

// Project includes
#include <Core/Designtime/BuildInTypes/Int32Type.h>
#include <Core/Designtime/BuildInTypes/VoidType.h>
#include <Core/Extensions/ExtensionMethod.h>
#include <Core/Runtime/BuildInTypes/Int32Type.h>
#include <Core/Runtime/BuildInTypes/StringType.h>
#include "Types.h"

// Forward declarations

// Namespace declarations
using namespace Slang;


namespace Curl {


class CurlReset: public Extensions::ExtensionMethod
{
public:
	CurlReset()
	: ExtensionMethod(0, "curl_reset", Designtime::VoidType::TYPENAME, Mutability::Modify)
	{
		ParameterList params;
		params.push_back(Parameter::CreateDesigntime("handle", Designtime::Int32Type::TYPENAME));

		setSignature(params);
	}


	Runtime::ControlFlow::E execute( const ParameterList& params, Runtime::Object* /*result*/ )
	{
		auto it = params.cbegin();
		auto paramHandle = (*it++).value().toInt();

		auto* request = getRequest( paramHandle );
		if ( request != nullptr ) {
			curl_easy_reset( request->Handle );
			// the default write function expects a FILE*, but we are writing into a string
			curl_easy_setopt( request->Handle, CURLOPT_WRITEFUNCTION, Extension::write_data );
		}

		return Runtime::ControlFlow::Normal;
	}
};


}


#endif
