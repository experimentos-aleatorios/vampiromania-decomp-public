; Auto-lifted from vog.exe RT_RCDATA/1111 — module 17_savegame_md5 (functions 559..581)

; === _fsavegame_initialize @ 0x0540f0 (448 B) ===
Function savegame_initialize(save_path$, filename$)
    Local slot_index
    For g_savegame = Each tsavegame
        Delete g_savegame
    Next
    For slot_index = 1 To 10
        g_savegame = New tsavegame
        g_savegame\level = 0
        g_savegame\game_time_ms = 0
    Next
    g_savegamepath = save_path
    g_savegamefilename = filename
    savegame_read()
    Return 0
End Function

; === _fsavegame_finalize @ 0x0542b0 (272 B) ===
Function savegame_finalize()
    Local slot.tsavegame*
    For slot = Each tsavegame
        Delete slot
    Next
    g_savegamepath = ""
    g_savegamefilename = ""
    Return 0
End Function

; === _fsavegame_create @ 0x0543c0 (448 B) ===
Function savegame_create()
    Local start_time
    Local path_type
    Local select_path_type
    start_time = MilliSecs()
    path_type = -1
    Repeat
        If start_time > (MilliSecs() + 2000)
            Return 0
        EndIf
        path_type = FileType(g_savegamepath)
        select_path_type = path_type
        Select select_path_type
            Case 0
                CreateDir(g_savegamepath)
            Case 1
                DeleteFile(g_savegamepath)
        End Select
    Until path_type = 2
    If FileType(((g_savegamepath + "\") + g_savegamefilename)) = 0
        savegame_flush()
    EndIf
    Return 1
End Function

; === _fsavegame_flush @ 0x054580 (608 B) ===
Function savegame_flush()
    Local file_handle
    Local checksum$
    file_handle = WriteFile(((g_savegamepath + "\") + g_savegamefilename))
    For g_savegame = Each tsavegame
        checksum = md5((Str(g_savegame\game_time_ms) + Str(g_savegame\level)))
        WriteInt(file_handle, g_savegame\game_time_ms Xor 691001)
        WriteInt(file_handle, g_savegame\level Xor 780103)
        WriteString(file_handle, inv_str(checksum))
    Next
    CloseFile(file_handle)
    Return
End Function

; === _fsavegame_write @ 0x0547e0 (64 B) ===
Function savegame_write()
    If savegame_create() = 0
        Return 0
    EndIf
    savegame_flush()
    Return 0
End Function

; === _fsavegame_read @ 0x054820 (752 B) ===
Function savegame_read()
    Local file_handle
    Local game_time_ms
    Local level
    Local checksum$
    If savegame_create() = 0
        Return 0
    EndIf
    file_handle = ReadFile(((g_savegamepath + "\") + g_savegamefilename))
    For g_savegame = Each tsavegame
        game_time_ms = ReadInt(file_handle) Xor 691001
        level = ReadInt(file_handle) Xor 780103
        checksum = inv_str(ReadString(file_handle))
        If md5((Str(game_time_ms) + Str(level))) <> checksum
            CloseFile(file_handle)
            savegame_write()
            Return 0
        EndIf
        g_savegame\level = level
        g_savegame\game_time_ms = game_time_ms
    Next
    CloseFile(file_handle)
    Return 1
End Function

; === _fsavegame_getslot @ 0x054b10 (160 B) ===
Function savegame_getslot(slot_num)
    Local cur_slot
    savegame_read()
    cur_slot = 1
    For g_savegame = Each tsavegame
        If cur_slot = slot_num
            Return slot_num
        EndIf
        cur_slot = cur_slot + 1
    Next
    Return 0
End Function

; === _fsavegame_putslot @ 0x054bb0 (192 B) ===
Function savegame_putslot(slot_num, level, game_time_ms)
    Local cur_slot
    cur_slot = 1
    For g_savegame = Each tsavegame
        If cur_slot = slot_num
            g_savegame\level = level
            g_savegame\game_time_ms = game_time_ms
            savegame_write()
            Return 0
        EndIf
        cur_slot = cur_slot + 1
    Next
    Return 0
End Function

; === _fsavegame_getmemoryslot @ 0x054c70 (144 B) ===
Function savegame_getmemoryslot(slot_num)
    Local cur_slot
    cur_slot = 1
    For g_savegame = Each tsavegame
        If cur_slot = slot_num
            Return slot_num
        EndIf
        cur_slot = cur_slot + 1
    Next
    Return 0
End Function

; === _fsavegame_getlevelname @ 0x054d00 (288 B) ===
Function savegame_getlevelname$(level)
    Local msg_key$
    msg_key = ("level" + Str(level)) + "name"
    Return msg(msg_key)
End Function

; === _fsavegame_getgametime @ 0x054e20 (1408 B) ===
Function savegame_getgametime$(game_time_ms)
    Local hours_str$
    Local minutes_str$
    Local seconds_str$
    Local centisecs_str$
    hours_str = Str((game_time_ms / 3600000))
    minutes_str = Str(((game_time_ms Mod 3600000) / 60000))
    seconds_str = Str(((game_time_ms Mod 60000) / 1000))
    centisecs_str = Str(((game_time_ms Mod 1000) / 10))
    Return (((((((((String("0", (2 - Len(hours_str))) + hours_str) + ":") + String("0", (2 - Len(minutes_str)))) + minutes_str) + ":") + String("0", (2 - Len(seconds_str)))) + seconds_str) + ".") + String("0", (2 - Len(centisecs_str)))) + centisecs_str
End Function

; === _finv_str @ 0x0553a0 (464 B) ===
Function inv_str$(src_str$)
    Local reversed_str$
    Local i
    reversed_str = ""
    For i = 1 To Len(src_str)
        reversed_str = reversed_str + Mid(src_str, ((Len(src_str) + 1) - i), 1)
    Next
    Return reversed_str
End Function

; === _fmd5 @ 0x055570 (6560 B) ===
Function md5$(message$)
    Local block_count
    Local i
    Local a
    Local b
    Local c
    Local d
    Local block_offset
    Local aa
    Local bb
    Local cc
    Local dd
    block_count = ((Len(message) + 8) Shr 6) + 1
    ; __bbUndimArray(md5_x)
    ; Dim md5_x(((block_count Shl 4) - 1))
    ; __bbDimArray(md5_x)
    For i = 0 To (block_count Shl 4) - 1
        md5_x(i) = 0
    Next
    For i = 0 To Len(message) - 1
        md5_x((i Shr 2)) = md5_x((i Shr 2)) Or (Asc(Mid(message, (i + 1), 1)) Shl ((i Mod 4) Shl 3))
    Next
    md5_x((i Shr 2)) = md5_x((i Shr 2)) Or (128 Shl ((i Mod 4) Shl 3))
    md5_x(((block_count Shl 4) - 2)) = Len(message) Shl 3
    a = 1732584193
    b = -271733879
    c = -1732584194
    d = 271733878
    For block_offset = 0 To (block_count Shl 4) - 1 Step 16
        aa = a
        bb = b
        cc = c
        dd = d
        a = md5_ff(a, b, c, d, md5_x((block_offset + 0)), 7, -680876936)
        d = md5_ff(d, a, b, c, md5_x((block_offset + 1)), 12, -389564586)
        c = md5_ff(c, d, a, b, md5_x((block_offset + 2)), 17, 606105819)
        b = md5_ff(b, c, d, a, md5_x((block_offset + 3)), 22, -1044525330)
        a = md5_ff(a, b, c, d, md5_x((block_offset + 4)), 7, -176418897)
        d = md5_ff(d, a, b, c, md5_x((block_offset + 5)), 12, 1200080426)
        c = md5_ff(c, d, a, b, md5_x((block_offset + 6)), 17, -1473231341)
        b = md5_ff(b, c, d, a, md5_x((block_offset + 7)), 22, -45705983)
        a = md5_ff(a, b, c, d, md5_x((block_offset + 8)), 7, 1770035416)
        d = md5_ff(d, a, b, c, md5_x((block_offset + 9)), 12, -1958414417)
        c = md5_ff(c, d, a, b, md5_x((block_offset + 10)), 17, -42063)
        b = md5_ff(b, c, d, a, md5_x((block_offset + 11)), 22, -1990404162)
        a = md5_ff(a, b, c, d, md5_x((block_offset + 12)), 7, 1804603682)
        d = md5_ff(d, a, b, c, md5_x((block_offset + 13)), 12, -40341101)
        c = md5_ff(c, d, a, b, md5_x((block_offset + 14)), 17, -1502002290)
        b = md5_ff(b, c, d, a, md5_x((block_offset + 15)), 22, 1236535329)
        a = md5_gg(a, b, c, d, md5_x((block_offset + 1)), 5, -165796510)
        d = md5_gg(d, a, b, c, md5_x((block_offset + 6)), 9, -1069501632)
        c = md5_gg(c, d, a, b, md5_x((block_offset + 11)), 14, 643717713)
        b = md5_gg(b, c, d, a, md5_x((block_offset + 0)), 20, -373897302)
        a = md5_gg(a, b, c, d, md5_x((block_offset + 5)), 5, -701558691)
        d = md5_gg(d, a, b, c, md5_x((block_offset + 10)), 9, 38016083)
        c = md5_gg(c, d, a, b, md5_x((block_offset + 15)), 14, -660478335)
        b = md5_gg(b, c, d, a, md5_x((block_offset + 4)), 20, -405537848)
        a = md5_gg(a, b, c, d, md5_x((block_offset + 9)), 5, 568446438)
        d = md5_gg(d, a, b, c, md5_x((block_offset + 14)), 9, -1019803690)
        c = md5_gg(c, d, a, b, md5_x((block_offset + 3)), 14, -187363961)
        b = md5_gg(b, c, d, a, md5_x((block_offset + 8)), 20, 1163531501)
        a = md5_gg(a, b, c, d, md5_x((block_offset + 13)), 5, -1444681467)
        d = md5_gg(d, a, b, c, md5_x((block_offset + 2)), 9, -51403784)
        c = md5_gg(c, d, a, b, md5_x((block_offset + 7)), 14, 1735328473)
        b = md5_gg(b, c, d, a, md5_x((block_offset + 12)), 20, -1926607734)
        a = md5_hh(a, b, c, d, md5_x((block_offset + 5)), 4, -378558)
        d = md5_hh(d, a, b, c, md5_x((block_offset + 8)), 11, -2022574463)
        c = md5_hh(c, d, a, b, md5_x((block_offset + 11)), 16, 1839030562)
        b = md5_hh(b, c, d, a, md5_x((block_offset + 14)), 23, -35309556)
        a = md5_hh(a, b, c, d, md5_x((block_offset + 1)), 4, -1530992060)
        d = md5_hh(d, a, b, c, md5_x((block_offset + 4)), 11, 1272893353)
        c = md5_hh(c, d, a, b, md5_x((block_offset + 7)), 16, -155497632)
        b = md5_hh(b, c, d, a, md5_x((block_offset + 10)), 23, -1094730640)
        a = md5_hh(a, b, c, d, md5_x((block_offset + 13)), 4, 681279174)
        d = md5_hh(d, a, b, c, md5_x((block_offset + 0)), 11, -358537222)
        c = md5_hh(c, d, a, b, md5_x((block_offset + 3)), 16, -722521979)
        b = md5_hh(b, c, d, a, md5_x((block_offset + 6)), 23, 76029189)
        a = md5_hh(a, b, c, d, md5_x((block_offset + 9)), 4, -640364487)
        d = md5_hh(d, a, b, c, md5_x((block_offset + 12)), 11, -421815835)
        c = md5_hh(c, d, a, b, md5_x((block_offset + 15)), 16, 530742520)
        b = md5_hh(b, c, d, a, md5_x((block_offset + 2)), 23, -995338651)
        a = md5_ii(a, b, c, d, md5_x((block_offset + 0)), 6, -198630844)
        d = md5_ii(d, a, b, c, md5_x((block_offset + 7)), 10, 1126891415)
        c = md5_ii(c, d, a, b, md5_x((block_offset + 14)), 15, -1416354905)
        b = md5_ii(b, c, d, a, md5_x((block_offset + 5)), 21, -57434055)
        a = md5_ii(a, b, c, d, md5_x((block_offset + 12)), 6, 1700485571)
        d = md5_ii(d, a, b, c, md5_x((block_offset + 3)), 10, -1894986606)
        c = md5_ii(c, d, a, b, md5_x((block_offset + 10)), 15, -1051523)
        b = md5_ii(b, c, d, a, md5_x((block_offset + 1)), 21, -2054922799)
        a = md5_ii(a, b, c, d, md5_x((block_offset + 8)), 6, 1873313359)
        d = md5_ii(d, a, b, c, md5_x((block_offset + 15)), 10, -30611744)
        c = md5_ii(c, d, a, b, md5_x((block_offset + 6)), 15, -1560198380)
        b = md5_ii(b, c, d, a, md5_x((block_offset + 13)), 21, 1309151649)
        a = md5_ii(a, b, c, d, md5_x((block_offset + 4)), 6, -145523070)
        d = md5_ii(d, a, b, c, md5_x((block_offset + 11)), 10, -1120210379)
        c = md5_ii(c, d, a, b, md5_x((block_offset + 2)), 15, 718787259)
        b = md5_ii(b, c, d, a, md5_x((block_offset + 9)), 21, -343485551)
        a = a + aa
        b = b + bb
        c = c + cc
        d = d + dd
    Next
    t_72 = wordtohex(a)
    t_74 = t_72 + wordtohex(b)
    t_76 = t_74 + wordtohex(c)
    Return Lower((t_76 + wordtohex(d)))
End Function

; === _fmd5_f @ 0x056f10 (64 B) ===
Function md5_f(x, y, z)
    Return (x And y) Or ((x Xor -1) And z)
End Function

; === _fmd5_g @ 0x056f50 (64 B) ===
Function md5_g(x, y, z)
    Return (x And z) Or (y And (z Xor -1))
End Function

; === _fmd5_h @ 0x056f90 (48 B) ===
Function md5_h(x, y, z)
    Return (x Xor y) Xor z
End Function

; === _fmd5_i @ 0x056fc0 (48 B) ===
Function md5_i(x, y, z)
    Return y Xor (x Or (z Xor -1))
End Function

; === _fmd5_ff @ 0x056ff0 (128 B) ===
Function md5_ff(a, b, c, d, x, s, ac)
    a = a + ((md5_f(b, c, d) + x) + ac)
    a = rotateleft(a, s)
    Return a + b
End Function

; === _fmd5_gg @ 0x057070 (128 B) ===
Function md5_gg(a, b, c, d, x, s, ac)
    a = a + ((md5_g(b, c, d) + x) + ac)
    a = rotateleft(a, s)
    Return a + b
End Function

; === _fmd5_hh @ 0x0570f0 (128 B) ===
Function md5_hh(a, b, c, d, x, s, ac)
    a = a + ((md5_h(b, c, d) + x) + ac)
    a = rotateleft(a, s)
    Return a + b
End Function

; === _fmd5_ii @ 0x057170 (128 B) ===
Function md5_ii(a, b, c, d, x, s, ac)
    a = a + ((md5_i(b, c, d) + x) + ac)
    a = rotateleft(a, s)
    Return a + b
End Function

; === _frotateleft @ 0x0571f0 (64 B) ===
Function rotateleft(value, shift_bits)
    Return (value Shl shift_bits) Or (value Shr (32 - shift_bits))
End Function

; === _fwordtohex @ 0x057230 (352 B) ===
Function wordtohex$(word_val)
    Local byte_idx
    Local byte_val
    Local hex_str$
    While byte_idx <= 3
        byte_val = (word_val Shr (byte_idx Shl 3)) And 255
        hex_str = hex_str + Right(("0" + Hex(byte_val)), 2)
        byte_idx = byte_idx + 1
    Wend
    Return hex_str
End Function
