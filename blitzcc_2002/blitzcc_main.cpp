#include "compiler/std.h"
#include "linker/linker.h"
#include "compiler/environ.h"
#include "compiler/parser.h"
#include "compiler/assem_x86/assem_x86.h"
#include "compiler/codegen_x86/codegen_x86.h"

#include <unistd.h>

// Standalone RT_RCDATA/1111 Module writer (mirrors linker/linker.cpp)
class LinuxBBModule : public Module {
public:
	LinuxBBModule() : data(0), data_sz(0), pc(0) {}
	~LinuxBBModule() { delete[] data; }

	void *link( Module * ) { return 0; }
	bool createExe( const char *, const char * ) { return false; }

	int getPC() { return pc; }

	void emit( int byte ) {
		ensure( 1 );
		data[pc++] = (char)byte;
	}
	void emitw( int word ) {
		ensure( 2 );
		int16_t w = (int16_t)word;
		memcpy( data + pc, &w, 2 );
		pc += 2;
	}
	void emitd( int dword ) {
		ensure( 4 );
		int32_t d = (int32_t)dword;
		memcpy( data + pc, &d, 4 );
		pc += 4;
	}
	void emitx( void *mem, int sz ) {
		ensure( sz );
		memcpy( data + pc, mem, sz );
		pc += sz;
	}
	bool addSymbol( const char *sym, int p ) {
		string t( sym );
		if( symbols.find( t ) != symbols.end() ) return false;
		symbols[t] = p;
		return true;
	}
	bool addReloc( const char *dest_sym, int p, bool pcrel ) {
		map<int,string> &rel = pcrel ? rel_relocs : abs_relocs;
		if( rel.find( p ) != rel.end() ) return false;
		rel[p] = string( dest_sym );
		return true;
	}
	bool findSymbol( const char *sym, int *p ) {
		map<string,int>::iterator it = symbols.find( string( sym ) );
		if( it == symbols.end() ) return false;
		*p = it->second;
		return true;
	}

	bool write1111( const string &path ) {
		ofstream out( path.c_str(), ios::binary );
		if( !out ) return false;

		int32_t sz = pc;
		out.write( (const char *)&sz, 4 );
		out.write( data, pc );

		sz = (int32_t)symbols.size();
		out.write( (const char *)&sz, 4 );
		for( map<string,int>::iterator it = symbols.begin(); it != symbols.end(); ++it ) {
			out.write( it->first.c_str(), it->first.size() + 1 );
			int32_t v = it->second;
			out.write( (const char *)&v, 4 );
		}

		sz = (int32_t)rel_relocs.size();
		out.write( (const char *)&sz, 4 );
		for( map<int,string>::iterator it = rel_relocs.begin(); it != rel_relocs.end(); ++it ) {
			out.write( it->second.c_str(), it->second.size() + 1 );
			int32_t v = it->first;
			out.write( (const char *)&v, 4 );
		}

		sz = (int32_t)abs_relocs.size();
		out.write( (const char *)&sz, 4 );
		for( map<int,string>::iterator it = abs_relocs.begin(); it != abs_relocs.end(); ++it ) {
			out.write( it->second.c_str(), it->second.size() + 1 );
			int32_t v = it->first;
			out.write( (const char *)&v, 4 );
		}
		return out.good();
	}

	size_t symCount() const { return symbols.size(); }
	size_t relCount() const { return rel_relocs.size(); }
	size_t absCount() const { return abs_relocs.size(); }

private:
	char *data;
	int data_sz, pc;
	map<string,int> symbols;
	map<int,string> rel_relocs, abs_relocs;

	void ensure( int n ) {
		if( pc + n <= data_sz ) return;
		data_sz = data_sz / 2 + data_sz;
		if( data_sz < pc + n ) data_sz = pc + n;
		char *old_data = data;
		data = d_new char[data_sz];
		if( old_data ) {
			memcpy( data, old_data, pc );
			delete[] old_data;
		}
	}
};

static Type *sigTypeOf( int c ) {
	switch( c ) {
	case '%': return Type::int_type;
	case '#': return Type::float_type;
	case '$': return Type::string_type;
	}
	return Type::void_type;
}

static bool loadRuntimeSyms( const string &path, Environ *runtimeEnviron ) {
	ifstream in( path.c_str() );
	if( !in ) {
		cerr << "ERROR: cannot open runtime syms file: " << path << endl;
		return false;
	}
	string line;
	int count = 0;
	while( getline( in, line ) ) {
		while( !line.empty() && ( line.back() == '\r' || line.back() == '\n' ) ) line.pop_back();
		if( line.empty() || line[0] == ';' ) continue;
		string s = line;
		if( s[0] == '_' ) continue;

		bool cfunc = false;
		if( s[0] == '!' ) {
			cfunc = true;
			s = s.substr( 1 );
		}

		size_t start = 0;
		Type *retType = Type::void_type;
		if( !isalpha( (unsigned char)s[0] ) ) {
			start = 1;
			retType = sigTypeOf( s[0] );
		}
		size_t k = 1;
		for( ; k < s.size(); ++k ) {
			if( !isalnum( (unsigned char)s[k] ) && s[k] != '_' ) break;
		}
		size_t end = k;
		DeclSeq *params = d_new DeclSeq();
		string name = s.substr( start, end - start );
		while( k < s.size() ) {
			Type *pt = sigTypeOf( s[k++] );
			size_t from = k;
			for( ; k < s.size() && ( isalnum( (unsigned char)s[k] ) || s[k] == '_' ); ++k ) {}
			string pname = s.substr( from, k - from );
			ConstType *defType = 0;
			if( k < s.size() && s[k] == '=' ) {
				size_t vfrom = ++k;
				if( k < s.size() && s[k] == '\"' ) {
					for( ++k; k < s.size() && s[k] != '\"'; ++k ) {}
					string strval = s.substr( vfrom + 1, k - vfrom - 1 );
					defType = d_new ConstType( strval );
					if( k < s.size() ) ++k;
				} else {
					if( k < s.size() && s[k] == '-' ) ++k;
					for( ; k < s.size() && ( isdigit( (unsigned char)s[k] ) || s[k] == '.' ); ++k ) {}
					if( pt == Type::int_type ) {
						int v = atoi( s.substr( vfrom, k - vfrom ) );
						defType = d_new ConstType( v );
					} else {
						float v = (float)atof( s.substr( vfrom, k - vfrom ) );
						defType = d_new ConstType( v );
					}
				}
			}
			params->insertDecl( pname, pt, DECL_PARAM, defType );
		}
		FuncType *f = d_new FuncType( retType, params, false, cfunc );
		string lname = tolower( name );
		if( !runtimeEnviron->funcDecls->findDecl( lname ) ) {
			runtimeEnviron->funcDecls->insertDecl( lname, f, DECL_FUNC );
			++count;
		}
	}
	return count > 0;
}

int main( int argc, char *argv[] ) {
	string in_file, out_file, asm_file, syms_file;
	bool debug = false, quiet = false;

	for( int k = 1; k < argc; ++k ) {
		string t = argv[k];
		if( t == "-d" ) debug = true;
		else if( t == "-q" ) quiet = true;
		else if( t == "--v2002" ) g_v2002_mode = true;
		else if( t == "-o" && k + 1 < argc ) out_file = argv[++k];
		else if( t == "-a" && k + 1 < argc ) asm_file = argv[++k];
		else if( t == "--syms" && k + 1 < argc ) syms_file = argv[++k];
		else if( in_file.empty() && t[0] != '-' ) in_file = t;
		else {
			cerr << "Usage: blitzcc_linux [--syms syms.txt] [-d] [-q] [-a out.asm] [-o out.1111] input.bb\n";
			return 1;
		}
	}
	if( in_file.empty() ) {
		cerr << "Missing input .bb file\n";
		return 1;
	}

	Environ *runtimeEnviron = d_new Environ( "", Type::int_type, 0, 0 );
	if( !syms_file.empty() ) {
		if( !loadRuntimeSyms( syms_file, runtimeEnviron ) ) return 1;
	}

	ifstream in( in_file.c_str() );
	if( !in ) {
		cerr << "Unable to open input file: " << in_file << endl;
		return 1;
	}

	vector<UserFunc> userFuncs;
	ProgNode *prog = 0;
	Environ *env = 0;
	LinuxBBModule *module = 0;

	try {
		if( !quiet ) cerr << "Parsing " << in_file << "..." << endl;
		Toker toker( in );
		Parser parser( toker );
		prog = parser.parse( in_file );

		if( !quiet ) cerr << "Semant..." << endl;
		env = prog->semant( runtimeEnviron );

		if( !quiet ) cerr << "Translating..." << endl;
		qstreambuf qbuf;
		iostream asmcode( &qbuf );
		Codegen_x86 codegen( asmcode, debug );
		prog->translate( &codegen, userFuncs );

		if( !asm_file.empty() ) {
			ofstream aout( asm_file.c_str() );
			aout.write( qbuf.data(), qbuf.size() );
		}

		if( !quiet ) cerr << "Assembling..." << endl;
		module = d_new LinuxBBModule();
		Assem_x86 assem( asmcode, module );
		assem.assemble();

		if( !out_file.empty() ) {
			if( !module->write1111( out_file ) ) {
				cerr << "Error writing " << out_file << endl;
				return 1;
			}
			if( !quiet ) {
				cerr << "Wrote " << out_file << ": code=" << module->getPC()
				     << " B, syms=" << module->symCount()
				     << ", rel=" << module->relCount()
				     << ", abs=" << module->absCount() << endl;
			}
		}
	} catch( Ex &x ) {
		int row = ( ( x.pos >> 16 ) & 65535 ) + 1;
		int col = ( x.pos & 65535 ) + 1;
		cerr << x.file << ":" << row << ":" << col << ": " << x.ex << endl;
		return 1;
	}

	delete module;
	delete prog;
	delete env;
	delete runtimeEnviron;
	return 0;
}
