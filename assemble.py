from ctypes import *
import sys,re
l=CDLL('libLLVM.so.19.1')
P=c_void_p; S=c_char_p; I=c_int
def fun(k,rt,*a):
 f=getattr(l,'LLVM'+k);f.restype=rt;f.argtypes=a;return f
for n in ['TargetInfo','Target','TargetMC','AsmPrinter','AsmParser']:fun('InitializeX86'+n,None)()
m=fun('ModuleCreateWithName',P,S)(b'vigia')
t=b'x86_64-pc-windows-msvc'
fun('SetTarget',None,P,S)(m,t)
target=P();err=S()
assert not fun('GetTargetFromTriple',I,S,P,P)(t,byref(target),byref(err))
tm=fun('CreateTargetMachine',P,P,S,S,S,I,I,I)(target,t,b'x86-64',b'',2,0,0)
s=open('main.s').read()
s=re.sub(r'^\s*\.(?:type|size|ident|file|hidden|local|section\s+\.note).*$', '',s,flags=re.M)
s=re.sub(r'\.section\s+\.rodata.*', '.section .rdata,"dr"',s)
s=s.replace('.section\t.text.startup,"ax",@progbits','.text')
s=re.sub(r'\.comm\s+(\S+),(\d+),\d+',r'.comm \1,\2,5',s)
imports=open('imports.s').read()
variables=set(re.findall(r'^\s*\.comm\s+(\w+),',s,re.M))
labels=set(re.findall(r'^(\w+):',imports,re.M))
if variables & labels:
 raise ValueError('Resource and variable name collision: '+str(variables & labels))
s+=imports
open('asm.s','w').write(s)
b=s.encode()
fun('SetModuleInlineAsm2',None,P,S,c_size_t)(m,b,len(b))
if fun('TargetMachineEmitToFile',I,P,P,S,I,P)(tm,m,b'main.obj',1,byref(err)):raise ValueError(err.value)
