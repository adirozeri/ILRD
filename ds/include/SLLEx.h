#ifndef __SLLEX_H__
#define __SLLEX_H__

typedef struct node{
	void *data;
	struct node *next;
}node_t;


/**
 * Function Name: Flip
 * 
 * Description:
 *   Flips a linked list's direction
 * 
 * Parameters:
 *   @param head - A node that points to the start of the linked list.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(n)
 * 
 * Returns:
 *   int - returns the new head node
 * 
 */
node_t *Flip(node_t* head);


/**
 * Function Name: IsEqual
 * 
 * Description:
 *   Compares 2 iterators addresses
 * 
 * Parameters:
 *   @param cmp1 - first SLL's element for the comparision.
 *   @param cmp2 - second SLL's element for the comparision.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   int - returns true (1) if the iterators are equal, false (0) otherwise
 * 
 */
int HasLoop(const node_t* head);


/**
 * Function Name: IsEqual
 * 
 * Description:
 *   Compares 2 iterators addresses
 * 
 * Parameters:
 *   @param cmp1 - first SLL's element for the comparision.
 *   @param cmp2 - second SLL's element for the comparision.
 *
 *  Space Complexity: O(1)
 *  Time Complexity: O(1)
 * 
 * Returns:
 *   int - returns true (1) if the iterators are equal, false (0) otherwise
 * 
 */
node_t* FindIntersection( node_t* head1,  node_t* head2);

#endif /*__SLLEX_H__*/