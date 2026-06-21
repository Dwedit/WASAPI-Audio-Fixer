#pragma once

typedef unsigned long ULONG;

template <class T>
static inline ULONG SafeRelease(T*& obj)
{
	ULONG refCount = 0;
	if (obj != NULL)
	{
		refCount = obj->Release();
		obj = NULL;
	}
	return refCount;
}
template <class T>
static inline ULONG SafeAddRef(T*& obj)
{
	ULONG refCount = 0;
	if (obj != NULL)
	{
		refCount = obj->AddRef();
	}
	return refCount;
}
