#pragma once

#include "CoreMinimal.h"

/*
 * Easily check a cluster of params is valid.
 * If not, it would directly return something or nothing.
 * The 'while' is for making sure the 'if function' doesn't affect subsequent operations. 
 */
#define IFRETURN(Obj, ...) \
	do { \
		if ( UNLIKELY( ! ( Obj ) ) ) { \
			return ##__VA_ARGS__; \
		} \
	} while(0);
