{ DHSTR.PAS: file name functions and national capitals for DH200.EXE.

  JustFilename, JustName and JustPathname are the well-known functions of
  TurboPower's string unit.  The names of the others are ours. }
{$A-,B-,F-,G+,I+,K+,R-,S-,V-,W+,X+}
unit DhStr;

interface

procedure SetCapitals;
procedure UseDefaultCapitals;
function JustFilename(PathName: string): string;
function JustName(PathName: string): string;
function JustPathname(PathName: string): string;

implementation

uses WinTypes, WinProcs, DhDpmi;

type
  CapitalTable = array[#$80..#$A5] of Char;

const
  DefaultCapitals: CapitalTable = (
    #$80, #$9A, 'E', 'A', #$8E, 'A', #$8F, #$80, 'E', 'E', 'E', 'I', 'I', 'I', #$8E, #$8F,
    #$90, #$92, #$92, 'O', #$99, 'O', 'U', 'U', 'Y', #$99, #$9A, #$9B, #$9C, #$9D, #$9E, #$9F,
    'A', 'I', 'O', 'U', #$A5, #$A5);
  DosDelimSet: set of Char = ['\', ':', #0];

type
  PointerWords = record
    Ofs, Seg: Word;
  end;

var
  Capitals: CapitalTable;
  CaseMap: Pointer;                  { DOS's own function, a real-mode address }

function JustFilename(PathName: string): string;
var
  I: Word;
begin
  I := Succ(Word(Length(PathName)));
  repeat
    Dec(I);
  until (PathName[I] in DosDelimSet) or (I = 0);
  JustFilename := Copy(PathName, Succ(I), 64);
end;

function JustName(PathName: string): string;
var
  DotPos: Byte;
begin
  PathName := JustFilename(PathName);
  DotPos := Pos('.', PathName);
  if DotPos > 0 then
    PathName := Copy(PathName, 1, DotPos - 1);
  JustName := PathName;
end;

function JustPathname(PathName: string): string;
var
  I: Word;
begin
  I := Succ(Word(Length(PathName)));
  repeat
    Dec(I);
  until (PathName[I] in DosDelimSet) or (I = 0);
  if I = 0 then
    JustPathname[0] := #0
  else if I = 1 then
    JustPathname := PathName[1]
  else if PathName[I] = '\' then
  begin
    if PathName[Pred(I)] = ':' then
      JustPathname := Copy(PathName, 1, I)
    else
      JustPathname := Copy(PathName, 1, Pred(I));
  end
  else
    JustPathname := Copy(PathName, 1, I);
end;

procedure UseDefaultCapitals;
begin
  Capitals := DefaultCapitals;
end;

function DosCapital(C: Char): Char;
var
  Regs: RealRegs;
  Error: Word;
begin
  FillChar(Regs, SizeOf(Regs), 0);
  Regs.EAX := Ord(C);
  Regs.CS := PointerWords(CaseMap).Seg;
  Regs.IP := PointerWords(CaseMap).Ofs;
  Error := CallRealProc(0, nil, Regs);
  DosCapital := Char(Regs.EAX);
end;

procedure FindCaseMap;
label
  Done;
var
  Regs: RealRegs;
  Buffer: LongInt;                   { selector in the low word, segment in the high word }
begin
  FillChar(Regs, SizeOf(Regs), 0);
  Regs.EAX := $3000;
  if RealInterrupt($21, Regs) <> 0 then
    Exit;
  Regs.EAX := Regs.EAX or $FF;       { was "and" meant?  It always leaves here }
  if Regs.EAX >= 2 then
    Exit;
  Buffer := GlobalDosAlloc(34);
  Regs.EAX := $3800;
  Regs.EDX := 0;
  Regs.DS := PointerWords(Buffer).Seg;
  if RealInterrupt($21, Regs) <> 0 then
    goto Done;
  Move(Ptr(PointerWords(Buffer).Ofs, $12)^, CaseMap, 4);
Done:
  Buffer := GlobalDosFree(PointerWords(Buffer).Ofs);
end;

procedure SetCapitals;
var
  C: Char;
begin
  UseDefaultCapitals;
  CaseMap := nil;
  FindCaseMap;
  if CaseMap <> nil then
    for C := #$80 to #$A5 do
      Capitals[C] := DosCapital(C);
end;

begin
  SetCapitals;
end.
