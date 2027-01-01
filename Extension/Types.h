
#ifndef Extensions_Curl_Types_h
#define Extensions_Curl_Types_h


// Library includes
#include <cstdint>
#include <curl/curl.h>
#include <map>
#include <string>

// Project includes
#include <Core/Common/Exceptions.h>
#include <Core/Extensions/ExtensionMethod.h>

// Forward declarations

// Namespace declarations


namespace Curl {


struct CurlRequest {
	CURL*		Handle { nullptr };
	std::string	Header;
	struct curl_slist* HeaderList { nullptr };
	std::string	Result;

	~CurlRequest() {
		curl_easy_cleanup( Handle );
		// free the list again
		curl_slist_free_all( HeaderList );
	}
};


typedef std::map<size_t, CurlRequest*> CurlRequests;

extern CurlRequests Requests;

void cleanup();
CurlRequest* getRequest( int64_t handle );	// returns nullptr for invalid and for already cleaned up handles
void init();


}


#endif
