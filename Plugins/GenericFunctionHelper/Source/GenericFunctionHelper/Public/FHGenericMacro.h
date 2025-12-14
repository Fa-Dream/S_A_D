#pragma once

#include "CoreMinimal.h"

/**
 * Easily check a cluster of params is valid.
 * If not, it would directly return something or nothing.
 * @note The 'while' is for making sure the 'check part' doesn't affect subsequent operations.
 * @param Expr The expression to check.
 * @param ... The return value if the 'Expr' is false.
 * @return If the '...' is empty, it would return nothing. Otherwise, it would return the first param.
 */
#define IFRETURN(Expr, ...) \
	do { \
		if ( UNLIKELY( ! (Expr) ) ) { \
			return ##__VA_ARGS__; \
		} \
	} while(0);
/**
 * Compare to IFRETURN, this one would make a log. \n
 * <b>Recommend to use this macro to return something and brings the log if this would happen some error</b>.
 * @param Expr The expression to check.
 * @param LogContent The log content. It would be called with the 'UE_LOG' macro or the Log macro defined in FHGenericMacro.h.
 * @param ... The return value if the 'Expr' is false.
 * @return If the '...' is empty, it would return nothing. Otherwise, it would return the first param.
 */
#define IFRETURNLOG(Expr, LogContent, ...) \
	do { \
		if ( UNLIKELY( ! (Expr) ) ) { \
			(LogContent); \
			return ##__VA_ARGS__; \
		} \
	} while(0);

/**
 * Easily check a cluster of params is valid.
 * If not, it would directly return something or nothing.
 * The 'while' is for making sure the 'if function' doesn't affect subsequent operations.
 * @param Expr The expression to check.
 * @param T The return value if the 'Expr' is true.
 * @param F The return value if the 'Expr' is false.
 */
#define ORRETURN(Expr, T, F) \
	do { \
		if ( UNLIKELY( (Expr) ) ) { \
			return T; \
		} \
		else { \
			return F; \
		} \
} while(0);


/* Log */
#define NORMAL_LOG(Temp, Format, ...) \
	UE_LOG(Temp, Log, TEXT(Format), ##__VA_ARGS__)
#define DEF_NORMAL_LOG(Format, ...) \
	NORMAL_LOG(LogTemp, Format, ##__VA_ARGS__)

#define WARNING_LOG(Temp, Format, ...) \
	UE_LOG(Temp, Warning, TEXT(Format), ##__VA_ARGS__)
#define DEF_WARNING_LOG(Format, ...) \
	WARNING_LOG(LogTemp, Format, ##__VA_ARGS__)

#define ERROR_LOG(Temp, Format, ...) \
	UE_LOG(Temp, Error, TEXT(Format), ##__VA_ARGS__)
#define DEF_ERROR_LOG(Format, ...) \
	ERROR_LOG(LogTemp, Format, ##__VA_ARGS__)


/* Debug Check */
#ifndef OVERRIDE_FUNC_CHECK
#define OVERRIDE_FUNC_CHECK(ClassName, FuncName) \
	UE_LOG(LogTemp, Fatal, TEXT("[ENFORCE_OVERRIDE] %s must override virtual function: %s::%s"), \
		*GetClass()->GetName(), \
		TEXT(#ClassName), \
		TEXT(#FuncName) \
	); \
	checkf(false, TEXT("Override required!"))
#endif


/* Screen Log */
#define SCREEN_DEBUG_LOG(Type, Time, Color, Format, ...) \
	GEngine->AddOnScreenDebugMessage( \
		Type, \
		Time, \
		Color, \
		FString::Printf(TEXT(Format), ##__VA_ARGS__) \
	);