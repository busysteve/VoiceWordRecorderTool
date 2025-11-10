
#include <fstream>
#include <iostream>
#include <ios>
#include <cstdio> // For fileno()
#include <ext/stdio_filebuf.h> // For __gnu_cxx::stdio_filebuf
#include <thread>
#include <atomic>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include "xmltag.h"


int main( int argc, char **argv )
{

	auto  dict = argv[1];
	std::string dir( argv[2] ); 
	short in;
	char  k;
	time_t t;
	char *line;
	size_t  sz;

	if( dir.length() > 1 )
		dir += "/";

	std::atomic<char> toggle = 0;

	auto enter_key = [&]() {

		int fd = open( "/tmp/keyfifo", O_RDONLY );
		//FILE* fp = fdopen( fd, "r" );

		//FILE* fp = fopen( "/tmp/keyfifo", "r" );

       		while ( read( fd, &k, sizeof(k) ) ) {
			if( k == 's' )
				toggle = 2;
			else if( k == 'd' )
				toggle = 3;
			else if( k == 'q' )
				toggle = 9;
			else if( toggle == 0 )
				toggle = 1;
			else if( toggle == 1 )
				toggle = 0;
       		}

		std::cerr << "Key check thread stopped!" << std::endl;
		exit(0);
	};
	
	srand( time(&t) );

	XMLTag xml;

	std::cerr << "Loading " << dict << std::endl << std::flush;
	std::cout << std::flush;

	try
	{
		xml.load(dict);
	}
	catch ( XMLTagException &e )
	{
		std::cerr << e.msg << std::endl;
		std::cerr << e.sample << std::endl;
		exit(1);
	}

	int cnt = xml["BODY"].count();
	
	std::cerr << "Loaded " << dict << std::endl;
	std::cerr << cnt << " records" << std::endl;
	std::cerr << std::flush;


	std::thread enter_thd( enter_key );
	enter_thd.detach();


	try
	{
	while( true )
	{
		auto num = rand() % ( cnt-1 );

		std::string wordname = xml["BODY"][ num ]["B"].value();

		std::cerr << std::endl << wordname << std::endl << std::endl;

		while( toggle == 0 )
		{
			std::cin.read( (char*)&in, sizeof(in) );
		}

		if( toggle == 2 )
		{
			std::cerr << "      **  skipped **" << std::endl;
			toggle = 0;
			continue;
		}


		if( toggle == 9 )
			exit(0);

		std::cerr << "          recording" << std::endl;
		
		std::ofstream outfile( dir + wordname + ".raw" );


		while( toggle == 1 )
		{
			std::cin.read( (char*)&in, sizeof(in) );
			outfile.write( (char*)&in, sizeof(in) );;
		}


		std::cerr << "          stopped" << std::endl;

		outfile.close();

		if( toggle == 3 )
		{
			std::string filename = dir + wordname + ".raw";
			std::cerr << "      **  deleting ** " << filename << std::endl;
			std::remove( filename.c_str() );
			toggle = 0;
		}
	}
	}
	catch ( XMLTagException &e )
	{
		std::cerr << e.msg << std::endl;
		std::cerr << e.sample << std::endl;
		exit(1);
	}
	
}



