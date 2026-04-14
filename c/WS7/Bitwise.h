#ifndef __BITWISE_H__
#define __BITWISE_H__

#include <stdio.h> /*printf*/

long Pow2(unsigned int x, unsigned int y); 

int IsPowOfTwoWithLoop(unsigned int n);
int IsPowOfTwoWithoutLoop(unsigned int n);

int AddOneWithLoop(int n); 
int AddOneWithoutLoop(int n);

void ThreeBitsOn(const unsigned int arr[], size_t size); 

unsigned char ByteMirrorWithLoop(unsigned char byte);
unsigned char ByteMirrorWithoutLoop(unsigned char byte);

int CheckSecondAndSixthBits(const unsigned char byte); 
int CheckSecondOrSixthBits(const unsigned char byte); 
unsigned char SwapThirdAndFifthBits(unsigned char byte); 

unsigned int ClosestDivisibleBySixteen(unsigned int n);

void SwapBitwise(unsigned char* a, unsigned char* b); 

int CountSetBitsWithLoop(int n);
int CountSetBitsWithoutLoop(int n);

void FloatAnalysis(float num); 

#endif /*__BITWISE_H__*/