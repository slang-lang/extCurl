
// Header
#include "Types.h"

// Library includes

// Project includes

// Namespace declarations


namespace Curl {


CurlRequests Requests;


void cleanup()
{
	for ( auto it = Requests.begin(); it != Requests.end(); ++it ) {
		delete it->second;
	}
	Requests.clear();
}

CurlRequest* getRequest( int64_t handle )
{
	auto it = handle > 0 ? Requests.find( static_cast<size_t>( handle ) ) : Requests.end();

	return it != Requests.end() ? it->second : nullptr;
}

void init()
{
	// initialize handles
	Requests.insert( std::make_pair( 0, nullptr ) );
}


}
