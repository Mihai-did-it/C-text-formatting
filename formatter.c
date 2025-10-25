//Mihai Lache
#include "List.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>



void data_printer(void *data)
{
    printf( "%s\n", (char*)data );
}

void L_helper(ListPtr wordsList,int width,FILE *outfile)
{
	char *my_word; //store each word added
	int increment = 0; //increase every iter
	int my_word_len;  
	int line_len=0;
	int check;
	int firstword=1;
	
	while(true){
		if(increment <lengthList(wordsList)){
			
			my_word =getList(wordsList, increment);
			my_word_len=strlen(my_word);
			
			if(!firstword){ //this to check if first word, but wrong since the 'i' wont reset on the new line. I think I need to make a flag to check if its on the new line (firstword)
			
				check=0;
				check+=1;//since its not first word add space between words
				check = check+my_word_len; //adding word
				check+=line_len; //checking against line its on
				
				if(check<=width){ //case that word will fit
					fprintf(outfile," ");
					fprintf(outfile,"%s",my_word);
					line_len =check;
					///dont reset first word cause already in the !firstword so no need to change
				}
				else{ //case that the word WONT fit
					//printf("\n"); //send to new line
					fprintf(outfile,"\n");
					//UPDATE LEN
					line_len =my_word_len;
					fprintf(outfile,"%s",my_word);
				}
				
				//increment+=1;
			}
			else if(firstword){
				//CASE THAT ItS the FIRST WORD
				
				check=0;
				check =check+my_word_len;
				if(check<=width){ //case that word will fit
					//printf(" "); NOT NEEDED FOR FIRST WORD 
					//printf("%s",my_word);
					fprintf(outfile,"%s",my_word);
					line_len =check; //check just word len here
					///now, reset first word cause already in the firstword so need to change
					firstword= 0;
					//increment +=1;
				}
				else{ //case that the word WONT fit
					//this will be an errror that can never solve, as 
					//its basically gonna keep trying to add a word longer than the width,
					//leading to infinite trys.
					//gonna just print error here. shouldnt reach anyways.
					printf("ERROR. word length is longer than width of line");
					break;
				}
				
			}
			
		}
		else if(increment>=lengthList(wordsList)){
			break;//kill while loop
		}
		increment+=1;//ADDED///FIX
	}
	fprintf(outfile,"\n" );
}





void R_helper(ListPtr wordsList, int width, FILE *outfile) {

//right align
//same idea as left alignn, but start with spaces, and add word after these spaces
// so spaces=width-word(adding) - words_already_there
//print spaces, then word/line
//just realized, that my approach right now is broken since the spaces arent being changed as more words get added
//so, i need to make a buffer, write to the middle of it (ends at end) then add spaces into buffer
//after calculating how many are needed 
// including spaces (against max width), then printing out spaces for alighment, then rest of words
//ANOTHER APROACH- calculate how many words can fit on the line in the first place, and then print appropriate spaces
//---thinking to iterate through the wordslist, calculating how many words I can fit 
//
        int list_len =lengthList(wordsList);
    	int line_len;
	int pos;
	int temp_total;
	char on_line[width+1];  //fill// WRONG//FIXED +1
	char *my_word;//store each word added
	int my_word_len;
	int space;
	
    	pos=0;//incrementn 
    	
    	while(pos <list_len){ //all
		line_len=0;
		
		while(pos <list_len ){
		    //now add words to line till hit width
		    my_word= getList(wordsList,pos );
		    my_word_len=strlen(my_word);
		    temp_total = my_word_len+line_len; //FIX
		    
		    if(line_len>0){ //for case of NON first word
		    	temp_total+=1;
		    }
		    
		    if(temp_total<=width ){ //if can still fit,add 
		    
		        if (line_len >0 ){ 
			    //if first word skip NOSPACE
			    on_line[line_len] = ' ';//after word
			    line_len++;
			}

		        //now addeach character of the word 
		        //into the line//increment to place next
		        for (int x=0; x <my_word_len;x++ ){
			    on_line[line_len ]= my_word[x];
			    line_len+=1;
			}

		        pos++;//inc loop
		    }
		    else{
		    
		        break;
		    }
		}
		
		on_line[line_len]='\0';//ADDED  //FIXED!!!
		
		space=width-line_len;
		//now write space FIRST
		for (int i=0 ;i<space;i++ ){
		    fprintf(outfile, " ");
		}//spaces should be set
		fprintf(outfile,"%s\n", on_line); //words//GOOD
    	}
}







void the_lrc(ListPtr wordsList, char *file) 
{
    char output[256];
    char lrc[128];//store LRC here
    scanf("%s", lrc);
    //!!!!!!!!!
    int width;
    scanf("%d", &width);
    
    //lrc 
    
    //1-L
    //2-R
    //3-C
    char *dic[]={"L" ,"R","C" };
    int stay=1;
    int i =0;
    int final=-1;
    
    while(stay){
        if (!strcmp(lrc, dic[i]))
        {
        	final = i;
        	stay = 0; //to end
        }
        else{
        	i=i+1;
        }
    }
    sprintf( output, "%s.%s%d" ,file,lrc,width );
    FILE *outfile=fopen(output,"w" );
    
    if(final!=-1){
    
    	if(final==0){
    		//L case
    		//CALL L helper here
    		L_helper(wordsList,width,outfile );
    		
    	}
    	if(final ==1){
    		//R case
    		//call R helper here
    		R_helper(wordsList,width,outfile);
    	}
    	if(final ==2){
    		//C case (xtra)
    		//c helper here
    		//break;
    	}
    	
    	fclose(outfile);
    
    }
    else{
    	//case that command not found
    	return;
    }
    

}

//now l helper


int main(int argc, char **argv) {
	// read input and create a list of "words"
	char command[128];
	//SO, to read in the input use stdin//then use fopen and fscanf to read from opened file 
	//MAKE SURE TO FCLOSE AFTER
	//the input file has ATLEAST one line of text
	
	char file[128];
	scanf("%s", file); //save name here (firstline

	
	FILE *input;
	input = fopen(file,"r" );
	
	/*
	if(input){/
	    printf("opened file !");
	}
	*/

	
	if(input){
		//break;
	}
	else{
		printf("error opening the input file.");
		//return NULL;
		return -1;
	}
	//now create a list, read through file and save it into the lsit
	//USE FSCANf
	ListPtr word_list =createList(data_printer);
	int flag=1;
	char temp[128];
	
	while(flag){
	
		if(fscanf(input,"%s",temp) !=EOF)
		{
			char* temp_copy =malloc( strlen(temp )+1);//broken//FIXED
			
			if (temp_copy) //check if allcoation good
			{
    				strcpy(temp_copy, temp);
    				appendList(word_list, temp_copy);
			}
			
			// WOKRING 
			////
			////
		
		}
		else{ //enter here iuf it reached the end of the file
			break;//maybe remove
			///
		}
	}
	fclose(input); //1
	
	//////NOW, words all coppied . find commands now
	
	//dont assume that all commands are valid
	// keep asking for user command to process
	// Note:  you must use your List ADT functions to process format commands
	
	flag=1;
	file[strlen(file)-3]='\0'; //remove .in //this is a bad idea cause if not .in it will break, but should be good

	while(flag){
		scanf("%s", command);
		
		///first doi the exit case
		if(!strcmp(command,"quit")){
			break;
		}
		if(!strcmp(command,"exit")){
			break;
		}
		else if(!strcmp(command, "format")){
			the_lrc(word_list,file);
		}
		else{
			printf("the command you entered is invalid");
		}
			
	
	}
	
	
	
	
	//FOR FREEES
	destroyList(&word_list);

	// be sure to release memory
	
	return 0;

}
