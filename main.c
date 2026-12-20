#include "MP3_Tag_Reader.h"
#include "MP3_Tag_Scanner.h"
#include "app_strings.h"

int main(int argc, char *argv[])
{
	setvbuf(stdout,nullptr,_IONBF,0); // This is for debugging only.
	DecisionInfo info = examine_parameters(argc,argv);

	switch (info.action)
	{
		case SCANNER:
			check_error(mp3_tag_scanner(info.filename));
			break;
		case MODIFIER:
			show_error(ERR_ARGS,true);
			break;
		case HELP:
			show_help();
			break;
		case VERSION:
			show_version();
			break;
		case ERROR:
			show_error(ERR_ARGS,true);
			break;
	}

	return 0;
}