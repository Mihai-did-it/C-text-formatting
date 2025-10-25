//Mihai Lache
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "List.h"
#include <assert.h>


ListPtr createList( void (*dataPrinter)(void *data) ) { //good
	// Your implementation of createList()
	
	struct ListObj* newlist= malloc( sizeof(struct ListObj ) ); //allocating
	//checkin if created 
	if(newlist)
	{
		newlist->length=0; 
		newlist->head =NULL; //list is empty rn
		
		newlist->dataPrinter =dataPrinter;//ADDED FORPRINT` //FIXED
		return newlist;
	}
	else{
		//if hits here. means there is a problem and il just rturn NULL
		return NULL;
	}
	//return newlist;//maybe dont need...//GOOD
}


///Adding helper to free all nodes
//section:
//1.free data in the node FIRST
//2. then free the node itself
//3. once the nodes are free, then free the list
////ALSO!!! set the pointer to NULL after done

void freeing_nodes(struct NodeObj* on_node)  //GOOD
{
	if(on_node){
		freeing_nodes(on_node->next); //recursive to free the next nodes 
		//free(on_node->data); //step 1//valgrind saying im erroring here
		free(on_node);//step2
		///free(*pL); ///WRONG//free the list and set to null INSIDE of DestroyLIst
	    	////*pL =NULL;
	}
	else{
		return; //case that node doesnt exist, should catch
	}
}

void destroyList(ListPtr *pL) { //GOOD
	// Your implementation of destroyList()
	
	
	//so basically the functon needs to take in pL which is a pointer
	//to the ListPtr function(which is also a pointer to ListObj)
	//now check for valid pointers
	
	if(pL&& *pL){ //if list is there there will be something to free,....
		
		//struct NodeObj* on_node = (*pL)->head; //first node (from head) of list
		// making helper
		/////freeing_nodes(pL->head); WRONG
		
		freeing_nodes( (*pL)-> head ); //free the nodes (and data inside)//NODEDATA//FIXED
		free(*pL); //frreing list itself. STEP3! now nul
		*pL = NULL; 
	}
	else
	{
		//if its NULL then theres nothing to free
		//return NULL; cant return NULL
		return;
	}
}
	

int lengthList(ListPtr L){//GOOD
	// Your implementation of lengthList()
	
	if(L)
	{
		return L->length;
	}
	else{
		//return NULL;//CANT RETURN NULL HERE
		return -1;
	}

}

void printList(ListPtr L) { //gooood
	// Your implementation of printList()
	
	if(L)
	{
		struct NodeObj* on_node=L->head;//first node here
		
		while( on_node)
		{
			
			L->dataPrinter(on_node->data);
			on_node = on_node-> next;
			
		}	
	}else{
		return;
	}
}


void *getList(ListPtr L, int i) {//GOOD
	// Your implementation of getList()
	
	if(L&& i< L->length )
	{
		int counter= 0;
		
		struct NodeObj* on_node =L->head;
		
		while( counter<i)//once the i is reached, should exit
		{
			on_node =on_node->next;
			counter+=1;
		} //now return the data for the i node
		
		return on_node->data;
	}
	else
	{ //the err case// (returns NULL if the entry doesnt exis)
		return NULL;
	}
}



void *deleteList(ListPtr L, int i) { //GOOD
	// Your implementation of deleteList()
	
	//1.forst check if list is valid (and if i is a valid index )
	//then iterate through list untill i'th index and delete a node
	//when deleting the node though, need to update the 'next'
	//AND change the length of L (->length)
	
	
	if( L&& i< L->length){//1
	
		//void* nodes_data; //this is giving a casting issue., changing itnow//GOOD
		struct NodeObj* nodes_data;
		int i_1 =i-1;
		//int last_elem =L->length -1;
		struct NodeObj* on_node =L->head;
		//normal output is looking good, but there is a big problem with the tests i added for deletelist. for some reason its not deleting if the 'i is the last element
		//adding check for if i is the last element at the begining to catch this errir
		
		
		//if(i==last_elem)
		//{
			//ADD it HERE????
			//so first iterate through L, and stop once last node 		        
			//Once its found update the previoous node -">next" USE TEMP 
			//ALSO, save the data of deleting node 
			//finally update the len, free the node+returndata
			
			
			//}//exit when foun
			//past node saved// check null or not first for setting next
			
			//free(on_node);		
			//past_node->next=NULL; //LASTELEM
			//LEN!!
			//L->length +=-1;
			//return nodes_data;
		//}
		
		
		
		if( i>0)
		{
			int counter =0;
			while(counter<i_1)
			{ //will end with on_node holding node b4 the delnode
				on_node =on_node->next;
				counter +=1;
			}
			nodes_data = on_node->next;
			nodes_data = nodes_data->data; //this will be the data inside of the node that needs to get deleted. Saving here
			
//now, i need to update on_node so that the 'next' doesnt point to the node I want deleted, but skip it.
//so something like on_node->next = on_node->next->next;// OK so the problem with this is that if i set ->next to skip the node i wanna delete, it will not be accessible (then I cant free it). Gonna try a temp to store it, then set the ->next to skip it.
			struct NodeObj* skipped = on_node->next; //store deleting node here
			//now change the ->next
			on_node->next= on_node->next->next; //now updated
			
			//free(skipped->data); //freed the data first//VALGRIND ERROR
			free(skipped);//free whole node now
			//LEN!!!
			L->length+=-1;
			return nodes_data;	
		}
		
		else if( i<0 ){
			return NULL;
		}
		else if( i==0){
			//here i just need to delete head, and update the new head
			L->head =on_node->next; //remember onnode is l->head
			nodes_data = on_node-> data;
			//adjust len here too
			L->length+=-1;
			free(on_node); //(head
			return nodes_data;
		}
	}else{
	
		return NULL;
	}
}

bool appendList(ListPtr L, void *data) {
	// Your implementation of appendList()
	
	if(L)
	{
	//now needs a new node,check it, fill data, set ->next to null (since end)
		struct NodeObj* my_node = malloc( sizeof(struct NodeObj) );
		//check
		if(my_node){
			my_node->data =data;
			my_node->next= NULL;
			//also have to check if the list has a head. if not, make the new node the head. if it has a head, then iterate to add in the last node.
			if(L->head){
				struct NodeObj* on_node= L->head;
				int flagger=0;
				while(flagger ==0){
					if(on_node->next){
						on_node = on_node->next;
					}else{
						flagger=1;
					}
				}
				on_node->next = my_node;
				
			}
			else{
				L->head = my_node;
			}
			L->length +=1;
			//return TRUE;//errors for some reason
			return true;
		
			
		}
		else{
			//case it failed
			//return FALSE; //also errors 
			return false;
		}
	
	}
	else{
		//return FALSE;
		return false;
	}	
	
	
}
