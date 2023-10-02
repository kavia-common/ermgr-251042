/**
 * Copyright 2023 Comcast Cable Communications Management, LLC
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include "essos-resmgr.h"

static bool gRunning;

static void signalHandler(int signum)
{
   fprintf(stderr,"ermgr: signalHandler: signum %d\n", signum);
   gRunning= false;
}

int main( int argc, const char *argv )
{
   struct sigaction sigint;

   sigint.sa_handler= signalHandler;
   sigemptyset(&sigint.sa_mask);
   sigint.sa_flags= SA_RESETHAND;
   sigaction(SIGINT, &sigint, NULL);

   fprintf(stderr,"ermgr: starting\n");
   bool rc= EssRMgrInit();
   if ( rc )
   {
      gRunning= true;
      for ( ; ; )
      {
         usleep( 300000 );
         if ( !gRunning )
         {
            fprintf(stderr,"ermgr: stopping\n");
            break;
         }
      }
      EssRMgrTerm();
   }
   fprintf(stderr,"ermgr: stopped\n");
}

