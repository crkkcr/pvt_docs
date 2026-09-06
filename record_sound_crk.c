#include <alsa/asoundlib.h>
#include <stdio.h>
#include <stdlib.h>

#if 0
// added a new comment to check if git works

byte positions

Positions	Sample Value		Description
1 - 4	         “RIFF”			Marks the file as a riff file. Characters are each 1 byte long.
5 - 8		 File size (integer)	Size of the overall file - 8 bytes, in bytes (32-bit integer). Typically, you’d fill this in after creation.
9 -12		“WAVE”			File Type Header. For our purposes, it always equals “WAVE”.
13-16		“fmt"			Format chunk marker. Includes trailing null
17-20		16			Length of format data as listed above
21-22		1			Type of format (1 is PCM) - 2 byte integer
23-24		2			Number of Channels - 2 byte integer
25-28		44100			Sample Rate - 32 bit integer. Common values are 44100 (CD), 48000 (DAT). 
					Sample Rate = Number of Samples per second, or Hertz.
29-32		176400			(Sample Rate * BitsPerSample * Channels) / 8.
33-34		4			(BitsPerSample * Channels) / 8.1 - 8 bit mono2 - 8 bit stereo/16 bit mono4 - 16 bit stereo
35-36		16			Bits per sample
37-40		“data”			“data” chunk header. Marks the beginning of the data section.
41-44		File size (data)	Size of the data section.

#endif 


#define PCM_DEVICE "default"

//#define MAX_WAV_DATA 1024

//char wav_data_array[MAX_WAV_DATA]; 

void read_input_data(snd_pcm_t *pcm_handle,
		void *  	buffer,
		snd_pcm_uframes_t  	size );
		




int main(int argc, char **argv)
{


	
	int no_of_channels;

	int period_size;

	snd_pcm_uframes_t frames;
	
	int no_frames_received;
	
	char *file_name ;
	
	int pcm;
	
	int rate, channels, seconds;
	
	char *buffer;//[50]; 
	
	int fd;
	
	snd_pcm_t *pcm_handle;
	
	snd_pcm_hw_params_t *params;
	
	//snd_pcm_sframes_t 
	long ret;

	long long loop =0;
	
	long no_frames = 500;
	
	file_name = "recorded.wav";
	
	if (argc < 4) {
		printf("Usage: %s <sample_rate> <channels> <seconds>\n",
								argv[0]);
		return -1;
	}

	rate 	 = atoi(argv[1]);
	channels = atoi(argv[2]);
	seconds  = atoi(argv[3]);
	
	buffer = (char*)malloc(20);//MAX_WAV_DATA*sizeof(char));
	
	printf("after malloc\n");

	// open PCM stream in capture mode
	
	  /* Open the PCM device in playback mode */
        if (pcm = snd_pcm_open(&pcm_handle, PCM_DEVICE,
                                        SND_PCM_STREAM_CAPTURE, 0) < 0)
        {
        
        printf("ERROR: Can't open \"%s\" PCM device. %s\n",
					PCM_DEVICE, snd_strerror(pcm));
        }

	printf("after snd_pcm_open\n");
	//set hardware parameters for capture 
	
	
	
	
	
	
	/* Allocate parameters object and fill it with default values*/
	snd_pcm_hw_params_alloca(&params);
	
	printf("after snd_pcm_hw_params_alloca\n");
	
	

	snd_pcm_hw_params_any(pcm_handle, params);
	
	printf("after snd_pcm_hw_params_any\n");
	
	

	/* Set parameters */
	if (pcm = snd_pcm_hw_params_set_access(pcm_handle, params,
					SND_PCM_ACCESS_RW_INTERLEAVED) < 0) 
		printf("ERROR: Can't set interleaved mode. %s\n", snd_strerror(pcm));
		
		printf("after snd_pcm_hw_params_set_access\n");
		
		

	if (pcm = snd_pcm_hw_params_set_format(pcm_handle, params,
						SND_PCM_FORMAT_S16_LE) < 0) 
		printf("ERROR: Can't set format. %s\n", snd_strerror(pcm));
		
		printf("after snd_pcm_hw_params_set_format\n");

	if (pcm = snd_pcm_hw_params_set_channels(pcm_handle, params, channels) < 0) 
		printf("ERROR: Can't set channels number. %s\n", snd_strerror(pcm));
		
		printf("after snd_pcm_hw_params_set_channels\n");

	if (pcm = snd_pcm_hw_params_set_rate_near(pcm_handle, params, &rate, 0) < 0) 
		printf("ERROR: Can't set rate. %s\n", snd_strerror(pcm));
		
		printf("after snd_pcm_hw_params_set_rate_near\n");
		
		//snd_pcm_hw_params(pcm_handle, params) ;

	/* Write parameters */
	//if (pcm = snd_pcm_hw_params(pcm_handle, params) < 0)
		//printf("ERROR: Can't set harware parameters. %s\n", snd_strerror(pcm));
		
		printf("after snd_pcm_hw_params\n");
		
		/* Allocate buffer to hold single period */
	//snd_pcm_hw_params_get_period_size(params, &frames, 0);
	
	
		



	//read the data from microphone and store it in a buffer
	
	#if 0
	snd_pcm_sframes_t snd_pcm_readi 	( 	snd_pcm_t *  	pcm,
		void *  	buffer,
		snd_pcm_uframes_t  	size 
	) 
	
	
	Parameters
	    pcm	PCM handle
	    buffer	frames containing buffer
	    size	frames to be read 
	#endif 
	
	
		
	while(loop < 1000000)
	{	
		//ret = read_input_data(pcm_handle,buffer,no_frames);  //< -- giving error
		
		read_input_data(pcm_handle,buffer,no_frames);  
		
		printf("after snd_pcm_readi\n");
		

		 if (ret < 0)
		 {
		  	 switch(ret)
		  	 {
		  	 
			  	 case -EBADFD:
			  	 
			  	 printf("PCM is not in the right state (#SND_PCM_STATE_PREPARED or #SND_PCM_STATE_RUNNING)");
			  	 break;
			  	 
			  	 case -EPIPE:
			  	 printf("an overrun occurred");
			  	 break;
			  	 
			  	 case -ESTRPIPE:
			  	 printf("a suspend event occurred (stream is suspended and waiting for an application recovery");
			  	 break; 
		  	 }
		 	
		 
		 }
		 
	loop++;	 
		 
	}
	
	
	//snd_pcm_readn(); 
	
	//write(0,);  // write the raw sound data to a buffer if needed


	//transfer the contents of buffer to a .wav file
	//put / convert the raw data in the buffer into a .wav file format 
	// sub steps. 1. create a file using fopen with w+ privilege.  2. put the .wav file header 3. put the received data into the .wav file.
	
	fd = open("recorded_file.wav", O_WRONLY | O_APPEND | O_CREAT, 0644);
	
	size_t n;
	
	loop = 1000;
	n = 50;
	
	while (loop > 0 )
	{
	
		write(fd,buffer,n);
	
		loop--;
	}
	
	close(fd);
	
	


}

void read_input_data(snd_pcm_t *pcm_handle,
		void *  	buffer,
		snd_pcm_uframes_t  	size )
{

snd_pcm_readi(pcm_handle,buffer,size);

}


