#include <chrono>
#include <cstdlib>
#include <iostream>
#include <process.h>
using namespace std::chrono;
int main( int argc, char *argv[])
{
   if ( argc < 2 ) { fprintf( stderr, "no command!\n"); exit( 1); }

// printf( "Running ");
// for (int i=1; i<argc; i++ ) { printf( "[%s] ", argv[ i]); }
// printf( "\n");

   auto handle = _spawnvp( _P_NOWAIT, argv[ 1], &argv[ 1]);
   if ( handle < 0 ) { perror( "_spawnv failed!"); exit( 1); }

   int status;
   auto start_time = high_resolution_clock::now();
   if ( _cwait( &status, handle, _WAIT_CHILD) == -1 ) { perror( "_cwait failed!"); exit( 1); }

   auto end_time = high_resolution_clock::now();
   auto duration = duration_cast<milliseconds>( end_time - start_time);
   fprintf( stderr, "ptime: %lld ms\n", duration.count());

   return( 0);
}

