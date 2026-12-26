; Auto-lifted from vog.exe RT_RCDATA/1111 — module 08_language (functions 138..140)

; === _floadlanguagefile @ 0x0139e0 (1600 B) ===
Function loadlanguagefile(filename$)
    Local line_str$
    Local eq_pos#
    Local phrase_count#
    Local cur_phrase.phrase
    phrase_count = 0.0
    glangfile = 0
    glangfile = ReadFile(filename)
    For cur_phrase = Each phrase
        Delete cur_phrase
    Next
    line_str = ReadLine(glangfile)
    While Eof(glangfile) = 0
        line_str = ""
        eq_pos = 0.0
        line_str = ReadLine(glangfile)
        If (line_str <> "") And (Left(line_str, 1) <> ";")
            eq_pos = Float(Instr(line_str, "=", 1))
            If eq_pos <> 0.0
                cur_phrase = New phrase
                cur_phrase\key = Lower(Left(line_str, Int((eq_pos - 1.0))))
                cur_phrase\value = Right(line_str, Int((Float(Len(line_str)) - eq_pos)))
                phrase_count = phrase_count + 1.0
                glangindex = (((glangindex + Lower(Left(line_str, Int((eq_pos - 1.0))))) + "=") + Str(Int(phrase_count))) + ";"
            EndIf
        EndIf
    Wend
    CloseFile(glangfile)
End Function

; === _floadlanguagedescription @ 0x014020 (288 B) ===
Function loadlanguagedescription$(filename$)
    Local description$
    glangfile = 0
    glangfile = ReadFile(filename)
    description = ReadLine(glangfile)
    CloseFile(glangfile)
    Return description
End Function

; === _fmsg @ 0x014140 (1248 B) ===
Function msg$(key$)
    Local match_pos#
    Local semi_pos#
    Local entry_str$
    Local scan_idx#
    Local target_idx#
    Local found_flag
    Local unset_false
    Local cur_phrase.phrase
    match_pos = 0.0
    Repeat
        found_flag = unset_false
        match_pos = Float(Instr(glangindex, Lower(key), Int((match_pos + 1.0))))
        If match_pos > 0.0
            If Mid(glangindex, Int((match_pos + Float(Len(key)))), 1) = "="
                semi_pos = Float(Instr(glangindex, ";", Int(match_pos)))
                entry_str = Mid(glangindex, Int(match_pos), Int((semi_pos - match_pos)))
                scan_idx = Float(Instr(entry_str, "=", 1))
                target_idx = Float(Right(entry_str, Int((Float(Len(entry_str)) - scan_idx))))
                scan_idx = 0.0
                For cur_phrase = Each phrase
                    scan_idx = scan_idx + 1.0
                    If scan_idx = target_idx
                        Return cur_phrase\value
                    EndIf
                Next
            EndIf
        EndIf
    Until match_pos = 0.0
    Return "Key Not Found"
End Function
