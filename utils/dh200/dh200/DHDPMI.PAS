{ DHDPMI.PAS: real-mode calls through DPMI for DH200.EXE.  The names are ours. }
{$A-,B-,F-,G+,I+,K+,R-,S-,V-,W+,X+}
unit DhDpmi;

interface

type
  RealRegs = record                  { the register list of DPMI functions 0300h and 0301h }
    EDI, ESI, EBP, Reserved: LongInt;
    EBX, EDX, ECX, EAX: LongInt;
    Flags, ES, DS, FS, GS, IP, CS, SP, SS: Word;
  end;

function CallRealProc(Count: Word; Stack: Pointer; var Regs: RealRegs): Word; export;
function RealInterrupt(Number: Byte; var Regs: RealRegs): Word; export;

implementation

function CallRealProc(Count: Word; Stack: Pointer; var Regs: RealRegs): Word; assembler;
asm
        push    ds
        mov     cx,Count
        jcxz    @@2
        lds     si,Stack
        mov     ax,cx
        dec     ax
        shl     ax,1
        add     si,ax
        std
@@1:    lodsw
        push    ax
        loop    @@1
@@2:    cld
        xor     bx,bx
        mov     cx,Count
        les     di,Regs
        mov     ax,0301h
        int     31h
        jc      @@3
        xor     ax,ax
@@3:    mov     bx,Count
        shl     bx,1
        add     sp,bx
        pop     ds
end;

function RealInterrupt(Number: Byte; var Regs: RealRegs): Word; assembler;
asm
        xor     bx,bx
        mov     bl,Number
        xor     cx,cx
        les     di,Regs
        mov     ax,0300h
        int     31h
        jc      @@1
        xor     ax,ax
@@1:
end;

end.
