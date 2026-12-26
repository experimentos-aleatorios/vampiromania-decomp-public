#include "stdutil.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <unistd.h>

using namespace std;

void trackmem( bool enable ){
	(void)enable;
}

void checkmem( ostream &out ){
	(void)out;
}

int atoi( const string &s ){
	return ::atoi( s.c_str() );
}

double atof( const string &s ){
	return ::atof( s.c_str() );
}

char *itoa( int value, char *str, int base ){
	if( base == 10 ){
		snprintf( str, 32, "%d", value );
	}else if( base == 16 ){
		snprintf( str, 32, "%x", (unsigned int)value );
	}else{
		snprintf( str, 32, "%d", value );
	}
	return str;
}

string itoa( int n ){
	char buff[32];
	snprintf( buff, sizeof(buff), "%d", n );
	return string( buff );
}

string ftoa( float n ){
	if( std::isnan( n ) ) return "NaN";
	if( std::isinf( n ) ) return n > 0.0f ? "Infinity" : "-Infinity";

	// Match Blitz3D Floyd ftoa formatting (6 significant digits, fixed for [-4..8])
	static const int digits = 6;
	int eNeg = -4, ePos = 8;
	int dec = 0, sign = 0;
	char *ec = ecvt( (double)n, digits, &dec, &sign );
	string t( ec );

	if( dec <= eNeg + 1 || dec > ePos ){
		char buffer[64];
		return string( gcvt( (double)n, digits, buffer ) );
	}

	if( dec <= 0 ){
		t = "0." + string( -dec, '0' ) + t;
		dec = 1;
	}else if( dec < digits ){
		t = t.substr( 0, dec ) + "." + t.substr( dec );
	}else{
		t = t + string( dec - digits, '0' ) + ".0";
		dec += dec - digits;
	}

	int dp1 = dec + 1, p = (int)t.length();
	while( --p > dp1 && t[p] == '0' ){}
	t = string( t, 0, ++p );

	return sign ? "-" + t : t;
}

string tolower( const string &s ){
	string t = s;
	for( size_t k = 0; k < t.size(); ++k ) t[k] = (char)::tolower( (unsigned char)t[k] );
	return t;
}

string toupper( const string &s ){
	string t = s;
	for( size_t k = 0; k < t.size(); ++k ) t[k] = (char)::toupper( (unsigned char)t[k] );
	return t;
}

string fullfilename( const string &t ){
	char resolved[PATH_MAX];
	if( realpath( t.c_str(), resolved ) ) return string( resolved );
	return t;
}

string filenamepath( const string &t ){
	string f = fullfilename( t );
	size_t p = f.find_last_of( "/\\" );
	if( p == string::npos ) return "";
	return f.substr( 0, p + 1 );
}

string filenamefile( const string &t ){
	string f = fullfilename( t );
	size_t p = f.find_last_of( "/\\" );
	if( p == string::npos ) return f;
	return f.substr( p + 1 );
}

const int MIN_SIZE = 256;

qstreambuf::qstreambuf(){
	buf = d_new char[MIN_SIZE];
	setg( buf, buf, buf );
	setp( buf, buf + MIN_SIZE );
}

qstreambuf::~qstreambuf(){
	delete[] buf;
}

int qstreambuf::size(){
	return (int)( pptr() - gptr() );
}

char *qstreambuf::data(){
	return gptr();
}

qstreambuf::int_type qstreambuf::underflow(){
	if( gptr() == egptr() ){
		if( gptr() == pptr() ) return traits_type::eof();
		setg( gptr(), gptr(), pptr() );
	}
	return traits_type::to_int_type( *gptr() );
}

qstreambuf::int_type qstreambuf::overflow( qstreambuf::int_type c ){
	if( c == traits_type::eof() ) return c;

	if( pptr() == epptr() ){
		int sz = size();
		int n_sz = sz * 2;
		if( n_sz < MIN_SIZE ) n_sz = MIN_SIZE;
		char *n_buf = d_new char[n_sz];
		memcpy( n_buf, gptr(), sz );
		delete[] buf;
		buf = n_buf;
		setg( buf, buf, buf + sz );
		setp( buf + sz, buf + n_sz );
	}

	*pptr() = traits_type::to_char_type( c );
	pbump( 1 );
	return traits_type::not_eof( c );
}
