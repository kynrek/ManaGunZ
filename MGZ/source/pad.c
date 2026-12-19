#include "pad.h"
#include <sysutil/sysutil.h>
#include <sys/systime.h>

unsigned temp_pad=0, new_pad = 0, old_pad = 0;

padInfo padinfo;
padData paddata;
int pad_alive=0;

int rumble1_on  = 0;
int rumble2_on  = 0;
int last_rumble = 0;

unsigned ps3pad_read()
{
    int n;

    padActParam actparam;

    pad_alive = 0;

    sysUtilCheckCallback();

    ioPadGetInfo(&padinfo);

    // Read every connected pad and merge the buttons, so a virtual pad
    // (webMAN /pad.ps3) works next to the real controller.
    {
        static unsigned pad_cache[MAX_PADS];
        int first = -1;
        unsigned merged = 0;
        for(n = 0; n < MAX_PADS; n++) {
            if(padinfo.status[n])  {
                paddata.len = 0;
                ioPadGetData(n, &paddata);
                pad_alive = 1;
                if(first < 0) {
                    // first pad: same behaviour as before
                    pad_cache[n] = (paddata.button[2] << 8) | (paddata.button[3] & 0xff);
                    first = n;
                } else if(paddata.len > 0) {
                    pad_cache[n] = (paddata.button[2] << 8) | (paddata.button[3] & 0xff);
                }
                merged |= pad_cache[n];
            } else pad_cache[n] = 0;
        }
        old_pad = merged;
        n = (first < 0) ? 0 : first;
    }

		
    if(!pad_alive) old_pad = 0;
    else {
        actparam.small_motor = 0;
		actparam.large_motor = 0;
        
        if(rumble1_on) {
            
			actparam.large_motor = 255;
              
            rumble1_on++;
          
            if(rumble1_on > 15) rumble1_on = 0;
          
        }

        if(rumble2_on) {
           
            actparam.small_motor = 1;

            rumble2_on++;

            if(rumble2_on > 10) rumble2_on = 0;
        }

        last_rumble = n;

        ioPadSetActDirect(n, &actparam);
    }
	
	new_pad = old_pad & (~temp_pad);
	temp_pad = old_pad;
	
	return old_pad;
}
