/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CStackFrame, the scope of the allocator stack as a class: the constructor marks the stack and the destructor releases what PvAllocStack
   took since. The two are stackframe.h's CStackFrame_Construct and CStackFrame_Destructor under the class's own symbols (__11CStackFrame,
   _$_11CStackFrame). It has no fields: neither function reads or writes the object, and a class with a word in it changes the frames of
   ForgetJtGuards and of FreeSwMqList_file.cpp. C++ only. */
#ifndef SLY2_CSTACKFRAME_H
#define SLY2_CSTACKFRAME_H
class CStackFrame {
public:
    CStackFrame();
    ~CStackFrame();
};
#endif
