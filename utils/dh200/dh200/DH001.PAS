{ DH001.PAS: DH200.EXE, the starter of Hangman's door help program.

  Takes the last three characters of its own name, DH200.EXE -> "200", and
  starts HANG200.EXE from its own directory.  If that is not there yet it
  first expands HANG200.EX_.  The names are ours. }
{$A-,B-,F-,G+,I+,K+,R-,S+,V-,W+,X+}
{$M 16384,16384}
{$S 1}
program DH001;

{$D dh001.EXE}

uses LZExpand, WinCrt, WinTypes, WinProcs, Strings, DhStr;

var
  Path: array[0..255] of Char;
  Directory: string;
  OwnName: string;
  Number: string;
  Target: string;
  F: Text;
  Info: TOFStruct;
  Source, Copied: Integer;

begin
  GetModuleFileName(HInstance, Path, 255);
  Directory := JustPathname(StrPas(Path));
  OwnName := JustFilename(StrPas(Path));
  Number := Copy(JustName(OwnName), Length(JustName(OwnName)) - 2, 3);
  Target := Directory + '\' + 'HANG' + Number + '.EXE';
  StrPCopy(Path, Directory + '\' + 'HANG' + Number + '.EXE');
  Assign(F, StrPas(Path));
  {$I-} Reset(F); {$I+}
  if IOResult = 0 then
  begin
    Close(F);
    StrPCopy(Path, Target);
    WinExec(Path, sw_ShowNormal);
  end
  else
  begin
    StrPCopy(Path, Directory + '\' + 'HANG' + Number + '.EX_');
    Assign(F, StrPas(Path));
    {$I-} Reset(F); {$I+}
    if IOResult = 0 then
    begin
      Close(F);
      Source := LZOpenFile(Path, Info, of_Read);
      if Source < 0 then
        MessageBox(0, 'There was an error installing Hangman!', 'Error', mb_IconStop)
      else
      begin
        StrPCopy(Path, Target);
        Copied := LZOpenFile(Path, Info, of_Create);
        if Copied < 0 then
        begin
          MessageBox(0, 'There was an error installing Hangman!', 'Error', mb_IconStop);
          LZClose(Source);
        end
        else
        begin
          LZCopy(Source, Copied);
          LZClose(Source);
          LZClose(Copied);
          StrPCopy(Path, Target);
          WinExec(Path, sw_ShowNormal);
        end;
      end;
    end;
  end;
end.
