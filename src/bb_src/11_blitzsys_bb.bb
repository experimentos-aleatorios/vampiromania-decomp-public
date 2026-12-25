; Auto-lifted from vog.exe RT_RCDATA/1111 — module 11_blitzsys_bb (functions 175..244)

; === _fdllblitzsysinitialise @ 0x0195c0 (144 B) ===
Function dllblitzsysinitialise()
    Return CallDLL(sblitzsysdllnamea101b6, "InitialiseDLL", 0, 0)
End Function

; === _fdllwriteprivateprofilestring @ 0x019650 (928 B) ===
Function dllwriteprivateprofilestring(filename$, section$, key$, value$)
    Local bank_size
    Local in_bank
    Local result
    Local offset
    bank_size = (((Len(filename) + Len(section)) + Len(key)) + Len(value)) + 4
    in_bank = CreateBank(bank_size)
    pokestring(in_bank, filename, 0)
    offset = Len(filename) + 1
    pokestring(in_bank, section, offset)
    offset = (Len(section) + offset) + 1
    pokestring(in_bank, key, offset)
    offset = (Len(key) + offset) + 1
    pokestring(in_bank, value, offset)
    result = CallDLL(sblitzsysdllnamea101b6, "WPPSWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetprivateprofilestring @ 0x0199f0 (1168 B) ===
Function dllgetprivateprofilestring$(filename$, section$, key$, default_value$, buffer_size)
    Local bank_size
    Local in_bank
    Local out_bank
    Local result
    Local offset
    Local value_str$
    bank_size = (((Len(filename) + Len(section)) + Len(key)) + Len(default_value)) + 4
    in_bank = CreateBank(bank_size)
    out_bank = CreateBank(buffer_size)
    pokestring(in_bank, filename, 0)
    offset = Len(filename) + 1
    pokestring(in_bank, section, offset)
    offset = (Len(section) + offset) + 1
    pokestring(in_bank, key, offset)
    offset = (Len(key) + offset) + 1
    pokestring(in_bank, default_value, offset)
    result = CallDLL(sblitzsysdllnamea101b6, "GPPSWrapper", in_bank, out_bank)
    If result <> 0
        value_str = peekstring(out_bank, 0)
    Else
        value_str = default_value
    EndIf
    FreeBank(in_bank)
    FreeBank(out_bank)
    Return value_str
End Function

; === _fdllmessagebox @ 0x019e80 (608 B) ===
Function dllmessagebox(title$, message$, flags)
    Local bank_size
    Local in_bank
    Local result
    Local offset
    bank_size = (Len(title) + Len(message)) + 6
    in_bank = CreateBank(bank_size)
    pokestring(in_bank, title, 0)
    offset = Len(title) + 1
    pokestring(in_bank, message, offset)
    offset = (Len(message) + offset) + 1
    PokeInt(in_bank, offset, flags)
    result = CallDLL(sblitzsysdllnamea101b6, "MsgBoxWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllmessagebeep @ 0x01a0e0 (256 B) ===
Function dllmessagebeep(beep_type)
    Local unused_size
    Local in_bank
    Local result
    Local unused_offset
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, beep_type)
    result = CallDLL(sblitzsysdllnamea101b6, "MsgBeepWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllfindwindow @ 0x01a1e0 (352 B) ===
Function dllfindwindow(window_title$)
    Local bank_size
    Local in_bank
    Local hwnd
    Local unused_offset
    bank_size = Len(window_title) + 1
    in_bank = CreateBank(bank_size)
    pokestring(in_bank, window_title, 0)
    hwnd = CallDLL(sblitzsysdllnamea101b6, "FindWindowWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return hwnd
End Function

; === _fdllpositionwindow @ 0x01a340 (304 B) ===
Function dllpositionwindow(hwnd, x, y)
    Local unused_size
    Local in_bank
    Local result
    Local unused_offset
    in_bank = CreateBank(12)
    PokeInt(in_bank, 0, hwnd)
    PokeInt(in_bank, 4, x)
    PokeInt(in_bank, 8, y)
    result = CallDLL(sblitzsysdllnamea101b6, "PositionWindowWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllsetwindowpos @ 0x01a470 (400 B) ===
Function dllsetwindowpos(hwnd, insert_after, x, y, width, height, flags)
    Local in_bank
    Local result
    in_bank = CreateBank(28)
    PokeInt(in_bank, 0, hwnd)
    PokeInt(in_bank, 4, insert_after)
    PokeInt(in_bank, 8, x)
    PokeInt(in_bank, 12, y)
    PokeInt(in_bank, 16, width)
    PokeInt(in_bank, 20, height)
    PokeInt(in_bank, 24, flags)
    result = CallDLL(sblitzsysdllnamea101b6, "SetWindowPosWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetwindowx @ 0x01a600 (240 B) ===
Function dllgetwindowx(hwnd)
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, hwnd)
    result = CallDLL(sblitzsysdllnamea101b6, "GetWindowXWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetwindowy @ 0x01a6f0 (240 B) ===
Function dllgetwindowy(hwnd)
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, hwnd)
    result = CallDLL(sblitzsysdllnamea101b6, "GetWindowYWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetwindowwidth @ 0x01a7e0 (240 B) ===
Function dllgetwindowwidth(hwnd)
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, hwnd)
    result = CallDLL(sblitzsysdllnamea101b6, "GetWindowWidthWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetwindowheight @ 0x01a8d0 (240 B) ===
Function dllgetwindowheight(hwnd)
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, hwnd)
    result = CallDLL(sblitzsysdllnamea101b6, "GetWindowHeightWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllshowwindow @ 0x01a9c0 (272 B) ===
Function dllshowwindow(hwnd, cmd_show)
    Local unused_size
    Local in_bank
    Local result
    in_bank = CreateBank(8)
    PokeInt(in_bank, 0, hwnd)
    PokeInt(in_bank, 4, cmd_show)
    result = CallDLL(sblitzsysdllnamea101b6, "ShowWindowWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetopenfilename @ 0x01aad0 (944 B) ===
Function dllgetopenfilename$(title$, initial_dir$, filter$, flags, buffer_size)
    Local bank_size
    Local in_bank
    Local out_bank
    Local result
    Local filename$
    Local offset
    bank_size = (((Len(title) + Len(initial_dir)) + Len(filter)) + 4) + 4
    in_bank = CreateBank(bank_size)
    out_bank = CreateBank(buffer_size)
    PokeInt(in_bank, 0, flags)
    pokestring(in_bank, initial_dir, 4)
    offset = (Len(initial_dir) + 1) + 4
    pokestring(in_bank, title, offset)
    offset = (Len(title) + offset) + 1
    pokestring(in_bank, filter, offset)
    result = CallDLL(sblitzsysdllnamea101b6, "GetOpenFileNameWrapper", in_bank, out_bank)
    If result = 1
        filename = peekstring(out_bank, 0)
    EndIf
    FreeBank(in_bank)
    FreeBank(out_bank)
    Return filename
End Function

; === _fdllgetsavefilename @ 0x01ae80 (944 B) ===
Function dllgetsavefilename$(title$, initial_dir$, filter$, flags, buffer_size)
    Local bank_size
    Local in_bank
    Local out_bank
    Local result
    Local filename$
    Local offset
    bank_size = (((Len(title) + Len(initial_dir)) + Len(filter)) + 4) + 4
    in_bank = CreateBank(bank_size)
    out_bank = CreateBank(buffer_size)
    PokeInt(in_bank, 0, flags)
    pokestring(in_bank, initial_dir, 4)
    offset = (Len(initial_dir) + 1) + 4
    pokestring(in_bank, title, offset)
    offset = (Len(title) + offset) + 1
    pokestring(in_bank, filter, offset)
    result = CallDLL(sblitzsysdllnamea101b6, "GetSaveFileNameWrapper", in_bank, out_bank)
    If result = 1
        filename = peekstring(out_bank, 0)
    EndIf
    FreeBank(in_bank)
    FreeBank(out_bank)
    Return filename
End Function

; === _fdllgetspecialfolder @ 0x01b230 (400 B) ===
Function dllgetspecialfolder$(folder_id, buffer_size)
    Local unused_size
    Local in_bank
    Local out_bank
    Local result
    Local folder_path$
    in_bank = CreateBank(4)
    out_bank = CreateBank(buffer_size)
    PokeInt(in_bank, 0, folder_id)
    result = CallDLL(sblitzsysdllnamea101b6, "GetSpecialFolderWrapper", in_bank, out_bank)
    folder_path = peekstring(out_bank, 0)
    FreeBank(in_bank)
    FreeBank(out_bank)
    Return folder_path
End Function

; === _fdllpostmessage @ 0x01b3c0 (320 B) ===
Function dllpostmessage(hwnd, message, wparam, lparam)
    Local unused_size
    Local in_bank
    Local result
    in_bank = CreateBank(16)
    PokeInt(in_bank, 0, hwnd)
    PokeInt(in_bank, 4, message)
    PokeInt(in_bank, 8, wparam)
    PokeInt(in_bank, 12, lparam)
    result = CallDLL(sblitzsysdllnamea101b6, "PostMessageWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllchoosecolor @ 0x01b500 (304 B) ===
Function dllchoosecolor(color_bank, flags)
    Local unused_size
    Local out_bank
    Local result
    Local selected_color
    out_bank = CreateBank(4)
    PokeInt(color_bank, 68, flags)
    result = CallDLL(sblitzsysdllnamea101b6, "ChooseColorWrapper", color_bank, out_bank)
    If result <> 0
        selected_color = PeekInt(out_bank, 0)
    EndIf
    bchoosecolorfailedflaga101b6 = result
    FreeBank(out_bank)
    Return selected_color
End Function

; === _fdlllastchoosecoloursucceeded @ 0x01b630 (48 B) ===
Function dlllastchoosecoloursucceeded()
    Return bchoosecolorfailedflaga101b6
End Function

; === _fdllsimplechoosecolor @ 0x01b660 (128 B) ===
Function dllsimplechoosecolor(red, green, blue, flags)
    Local color_bank
    color_bank = dllcreatecolorbank()
    dllsetbankcolor(color_bank, 1, red, green, blue)
    Return dllchoosecolor(color_bank, flags)
End Function

; === _fdllcreatecolorbank @ 0x01b6e0 (64 B) ===
Function dllcreatecolorbank()
    Return CreateBank(72)
End Function

; === _fdllfreecolorbank @ 0x01b720 (64 B) ===
Function dllfreecolorbank(color_bank)
    If color_bank <> 0
        FreeBank(color_bank)
    EndIf
    Return
End Function

; === _fdllsetbankcolor @ 0x01b760 (144 B) ===
Function dllsetbankcolor(color_bank, slot_index, red, green, blue)
    slot_index = slot_index - 1
    If slot_index < 0
        slot_index = 0
    EndIf
    If slot_index > 16
        slot_index = 16
    EndIf
    PokeInt(color_bank, slot_index Shl 2, dllpackcolor(red, green, blue))
    Return 0
End Function

; === _fdllgetbankcolor @ 0x01b7f0 (112 B) ===
Function dllgetbankcolor(color_bank, slot_index)
    slot_index = slot_index - 1
    If slot_index < 0
        slot_index = 0
    EndIf
    If slot_index > 16
        slot_index = 16
    EndIf
    Return PeekInt(color_bank, (slot_index Shl 2))
End Function

; === _fdllpackcolor @ 0x01b860 (112 B) ===
Function dllpackcolor(red, green, blue)
    Local red_bits
    Local green_bits
    Local blue_bits
    red_bits = red And 255
    green_bits = (green And 255) Shl 8
    blue_bits = (blue And 255) Shl 16
    Return (blue_bits Or green_bits) Or red_bits
End Function

; === _fdllgetcolorred @ 0x01b8d0 (48 B) ===
Function dllgetcolorred(packed_color)
    Return packed_color And 255
End Function

; === _fdllgetcolorgreen @ 0x01b900 (48 B) ===
Function dllgetcolorgreen(packed_color)
    Return (packed_color And 65280) Shr 8
End Function

; === _fdllgetcolorblue @ 0x01b930 (48 B) ===
Function dllgetcolorblue(packed_color)
    Return (packed_color And 16711680) Shr 16
End Function

; === _fdllsetclipboardtext @ 0x01b960 (320 B) ===
Function dllsetclipboardtext(clip_text$)
    Local in_bank
    Local result
    in_bank = CreateBank((Len(clip_text) + 1))
    pokestring(in_bank, clip_text, 0)
    result = CallDLL(sblitzsysdllnamea101b6, "SetClipboardDataWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetclipboardtext @ 0x01baa0 (400 B) ===
Function dllgetclipboardtext$(buffer_size)
    Local unused_size
    Local result
    Local clip_text$
    Local out_bank
    clip_text = ""
    out_bank = CreateBank(buffer_size)
    result = CallDLL(sblitzsysdllnamea101b6, "GetClipboardDataWrapper", 0, out_bank)
    If result <> 0
        clip_text = peekstring(out_bank, 0)
    EndIf
    FreeBank(out_bank)
    Return clip_text
End Function

; === _fdllemptyclipboard @ 0x01bc30 (144 B) ===
Function dllemptyclipboard()
    Return CallDLL(sblitzsysdllnamea101b6, "EmptyClipboardWrapper", 0, 0)
End Function

; === _fdllgetclipboardtextdatasize @ 0x01bcc0 (144 B) ===
Function dllgetclipboardtextdatasize()
    Return CallDLL(sblitzsysdllnamea101b6, "GetClipboardDataSizeWrapper", 0, 0)
End Function

; === _fdllezgetclipboardtext @ 0x01bd50 (80 B) ===
Function dllezgetclipboardtext$()
    Return dllgetclipboardtext(dllgetclipboardtextdatasize())
End Function

; === _fdllchoosefont @ 0x01bda0 (288 B) ===
Function dllchoosefont(font_bank, flags, min_size, max_size)
    Local in_bank
    Local result
    in_bank = CreateBank(16)
    PokeInt(in_bank, 0, flags)
    PokeInt(in_bank, 4, min_size)
    PokeInt(in_bank, 8, max_size)
    result = CallDLL(sblitzsysdllnamea101b6, "ChooseFontWrapper", in_bank, font_bank)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetfontattribute @ 0x01bec0 (992 B) ===
Function dllgetfontattribute$(font_bank, attr_id)
    Local select_attr
    If font_bank <> 0
        select_attr = attr_id
        Select select_attr
            Case 2
                Return Str(PeekInt(font_bank, 0))
            Case 1
                Return Str(PeekInt(font_bank, 4))
            Case 3
                Return Str(PeekInt(font_bank, 8))
            Case 4
                Return Str(PeekInt(font_bank, 12))
            Case 5
                Return Str(PeekInt(font_bank, 16))
            Case 6
                Return Str(PeekByte(font_bank, 20))
            Case 7
                Return Str(PeekByte(font_bank, 21))
            Case 8
                Return Str(PeekByte(font_bank, 22))
            Case 9
                Return Str(PeekByte(font_bank, 23))
            Case 12
                Return Str(PeekByte(font_bank, 26))
            Case 13
                Return Str(PeekByte(font_bank, 27))
            Case 14
                Return Str(PeekInt(font_bank, 61))
            Case 15
                Return peekstring(font_bank, 28)
            Default
                Return "0"
        End Select
    EndIf
    Return ""
End Function

; === _fdllsetfontattribute @ 0x01c2a0 (1280 B) ===
Function dllsetfontattribute(font_bank, attr_id, attr_value$)
    Local select_attr
    If font_bank <> 0
        select_attr = attr_id
        Select select_attr
            Case 2
                PokeInt(font_bank, 0, Int((Float(attr_value) * 1.3333334)))
            Case 1
                PokeInt(font_bank, 4, Int(attr_value))
            Case 3
                PokeInt(font_bank, 8, Int(attr_value))
            Case 4
                PokeInt(font_bank, 12, Int(attr_value))
            Case 5
                PokeInt(font_bank, 16, Int(attr_value))
            Case 6
                PokeByte(font_bank, 20, Int(attr_value))
            Case 7
                PokeByte(font_bank, 21, Int(attr_value))
            Case 8
                PokeByte(font_bank, 22, Int(attr_value))
            Case 9
                PokeByte(font_bank, 23, Int(attr_value))
            Case 12
                PokeByte(font_bank, 26, Int(attr_value))
            Case 13
                PokeByte(font_bank, 27, Int(attr_value))
            Case 14
                PokeInt(font_bank, 61, Int(attr_value))
            Case 15
                pokestring(font_bank, Left(attr_value, 32), 28)
        End Select
    EndIf
    Return
End Function

; === _fdllcreatefontbank @ 0x01c7a0 (64 B) ===
Function dllcreatefontbank()
    Return CreateBank(65)
End Function

; === _fdllfreefontbank @ 0x01c7e0 (80 B) ===
Function dllfreefontbank(font_bank)
    If font_bank <> 0
        FreeBank(font_bank)
    EndIf
    Return 1
End Function

; === _fdllsetwindowzorder @ 0x01c830 (224 B) ===
Function dllsetwindowzorder(hwnd, z_order)
    Local win_x
    Local win_y
    Local win_width
    Local win_height
    win_x = dllgetwindowx(hwnd)
    win_y = dllgetwindowy(hwnd)
    win_width = dllgetwindowwidth(hwnd)
    win_height = dllgetwindowheight(hwnd)
    Return dllsetwindowpos(hwnd, z_order, win_x, win_y, win_width, win_height, 0)
End Function

; === _fdllcrc32bank @ 0x01c910 (144 B) ===
Function dllcrc32bank(bank)
    Return CallDLL(sblitzsysdllnamea101b6, "CRCBuffer", bank, 0)
End Function

; === _fdllcrc32file @ 0x01c9a0 (320 B) ===
Function dllcrc32file(filename$)
    Local in_bank
    Local result
    in_bank = CreateBank((Len(filename) + 1))
    pokestring(in_bank, filename, 0)
    result = CallDLL(sblitzsysdllnamea101b6, "CRCFile", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetvolumeinfo @ 0x01cae0 (560 B) ===
Function dllgetvolumeinfo$(root_path$, info_mode, buffer_size)
    Local unused_size
    Local in_bank
    Local out_bank
    Local result
    Local info_str$
    Local select_mode
    in_bank = CreateBank(buffer_size)
    out_bank = CreateBank(buffer_size)
    PokeInt(in_bank, 0, info_mode)
    pokestring(in_bank, root_path, 4)
    result = CallDLL(sblitzsysdllnamea101b6, "GetDriveInfoWrapper", in_bank, out_bank)
    info_str = peekstring(out_bank, 0)
    FreeBank(in_bank)
    FreeBank(out_bank)
    select_mode = info_mode
    Select select_mode
        Case 0, 1
            Return info_str
        Default
            Return Str(result)
    End Select
End Function

; === _fdllbrowseforfolder @ 0x01cd10 (592 B) ===
Function dllbrowseforfolder$(title$, flags, buffer_size)
    Local bank_size
    Local in_bank
    Local out_bank
    Local result
    Local folder_path$
    folder_path = ""
    bank_size = Len(title) + 5
    in_bank = CreateBank(bank_size)
    out_bank = CreateBank(buffer_size)
    PokeInt(in_bank, 0, flags)
    pokestring(in_bank, title, 4)
    result = CallDLL(sblitzsysdllnamea101b6, "BrowseForFolderWrapper", in_bank, out_bank)
    If result <> 0
        folder_path = peekstring(out_bank, 0)
    EndIf
    FreeBank(in_bank)
    FreeBank(out_bank)
    Return folder_path
End Function

; === _fdlldesktopdevicecaps @ 0x01cf60 (240 B) ===
Function dlldesktopdevicecaps(cap_index)
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, cap_index)
    result = CallDLL(sblitzsysdllnamea101b6, "DesktopDeviceCaps", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdlldesktopwidth @ 0x01d050 (64 B) ===
Function dlldesktopwidth()
    Return dlldesktopdevicecaps(8)
End Function

; === _fdlldesktopheight @ 0x01d090 (64 B) ===
Function dlldesktopheight()
    Return dlldesktopdevicecaps(10)
End Function

; === _fdlldesktopdepth @ 0x01d0d0 (64 B) ===
Function dlldesktopdepth()
    Return dlldesktopdevicecaps(12)
End Function

; === _fdllfindblitzruntimehwnd @ 0x01d110 (784 B) ===
Function dllfindblitzruntimehwnd(app_title$, close_prompt$)
    Local hwnd
    Local temp_title$
    Local rand_suffix$
    Local i
    rand_suffix = " "
    SeedRnd(MilliSecs())
    For i = 0 To 50
        rand_suffix = rand_suffix + Chr(Int(Rnd(65.0, 90.0)))
    Next
    temp_title = app_title + rand_suffix
    AppTitle(temp_title, "")
    hwnd = dllfindwindow(temp_title)
    SeedRnd(0)
    If hwnd = 0
        RuntimeError("Blitz window could not be found! Program Terminating!")
    EndIf
    AppTitle(app_title, close_prompt)
    Return hwnd
End Function

; === _fdllgetwindowthreadprocessid @ 0x01d420 (240 B) ===
Function dllgetwindowthreadprocessid(hwnd)
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, hwnd)
    result = CallDLL(sblitzsysdllnamea101b6, "GetWindowThreadProcessIdWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllsendmessage @ 0x01d510 (320 B) ===
Function dllsendmessage(hwnd, message, wparam, lparam)
    Local unused_size
    Local in_bank
    Local result
    in_bank = CreateBank(16)
    PokeInt(in_bank, 0, hwnd)
    PokeInt(in_bank, 4, message)
    PokeInt(in_bank, 8, wparam)
    PokeInt(in_bank, 12, lparam)
    result = CallDLL(sblitzsysdllnamea101b6, "SendMessageWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllreleasecapture @ 0x01d650 (144 B) ===
Function dllreleasecapture()
    Return CallDLL(sblitzsysdllnamea101b6, "ReleaseCaptureWrapper", 0, 0)
End Function

; === _fdllsystemmovewindow @ 0x01d6e0 (128 B) ===
Function dllsystemmovewindow(hwnd)
    Local result
    dllreleasecapture()
    result = dllsendmessage(hwnd, 161, 2, 0)
    If result = 0
        Return 0
    EndIf
    Return 1
End Function

; === _fdllcombinergn @ 0x01d760 (320 B) ===
Function dllcombinergn(dest_rgn, src_rgn1, src_rgn2, combine_mode)
    Local unused_size
    Local in_bank
    Local result
    in_bank = CreateBank(16)
    PokeInt(in_bank, 0, dest_rgn)
    PokeInt(in_bank, 4, src_rgn1)
    PokeInt(in_bank, 8, src_rgn2)
    PokeInt(in_bank, 12, combine_mode)
    result = CallDLL(sblitzsysdllnamea101b6, "CombineRgnWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllcreateellipticrgn @ 0x01d8a0 (320 B) ===
Function dllcreateellipticrgn(left_x, top_y, right_x, bottom_y)
    Local unused_size
    Local in_bank
    Local result
    in_bank = CreateBank(16)
    PokeInt(in_bank, 0, left_x)
    PokeInt(in_bank, 4, top_y)
    PokeInt(in_bank, 8, right_x)
    PokeInt(in_bank, 12, bottom_y)
    result = CallDLL(sblitzsysdllnamea101b6, "CreateEllipticRgnWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllcreaterectrgn @ 0x01d9e0 (320 B) ===
Function dllcreaterectrgn(left_x, top_y, right_x, bottom_y)
    Local unused_size
    Local in_bank
    Local result
    in_bank = CreateBank(16)
    PokeInt(in_bank, 0, left_x)
    PokeInt(in_bank, 4, top_y)
    PokeInt(in_bank, 8, right_x)
    PokeInt(in_bank, 12, bottom_y)
    result = CallDLL(sblitzsysdllnamea101b6, "CreateRectRgnWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllcreateroundrectrgn @ 0x01db20 (384 B) ===
Function dllcreateroundrectrgn(left_x, top_y, right_x, bottom_y, ellipse_width, ellipse_height)
    Local unused_size
    Local in_bank
    Local result
    in_bank = CreateBank(24)
    PokeInt(in_bank, 0, left_x)
    PokeInt(in_bank, 4, top_y)
    PokeInt(in_bank, 8, right_x)
    PokeInt(in_bank, 12, bottom_y)
    PokeInt(in_bank, 16, ellipse_width)
    PokeInt(in_bank, 20, ellipse_height)
    result = CallDLL(sblitzsysdllnamea101b6, "CreateRoundRectRgnWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllequalrgn @ 0x01dca0 (272 B) ===
Function dllequalrgn(rgn1, rgn2)
    Local unused_size
    Local in_bank
    Local result
    in_bank = CreateBank(8)
    PokeInt(in_bank, 0, rgn1)
    PokeInt(in_bank, 4, rgn2)
    result = CallDLL(sblitzsysdllnamea101b6, "EqualRgnWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllcreatepolygonrgn @ 0x01ddb0 (304 B) ===
Function dllcreatepolygonrgn(vertex_bank, fill_mode)
    Local unused_size
    Local in_bank
    Local result
    Local vertex_count
    vertex_count = (BankSize(vertex_bank) Sar 1) Sar 2
    in_bank = CreateBank(8)
    PokeInt(in_bank, 0, vertex_count)
    PokeInt(in_bank, 4, fill_mode)
    result = CallDLL(sblitzsysdllnamea101b6, "CreatePolygonRgnWrapper", in_bank, vertex_bank)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllcreatepolygonvertexarray @ 0x01dee0 (64 B) ===
Function dllcreatepolygonvertexarray(vertex_count)
    Return CreateBank(((vertex_count Shl 2) Shl 1))
End Function

; === _fdllsetpolygonvertexpoint @ 0x01df20 (128 B) ===
Function dllsetpolygonvertexpoint(vertex_bank, vertex_index, x, y)
    Local offset
    offset = (vertex_index Shl 2) Shl 1
    PokeInt(vertex_bank, offset, x)
    PokeInt(vertex_bank, offset + 4, y)
    Return
End Function

; === _fdllfreepolygonvertexarray @ 0x01dfa0 (48 B) ===
Function dllfreepolygonvertexarray(vertex_bank)
    FreeBank(vertex_bank)
    Return
End Function

; === _fdllsetwindowrgn @ 0x01dfd0 (304 B) ===
Function dllsetwindowrgn(hwnd, rgn, redraw)
    Local unused_size
    Local in_bank
    Local result
    in_bank = CreateBank(12)
    PokeInt(in_bank, 0, hwnd)
    PokeInt(in_bank, 4, rgn)
    PokeInt(in_bank, 8, redraw)
    result = CallDLL(sblitzsysdllnamea101b6, "SetWindowRgnWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdlldeleteobject @ 0x01e100 (240 B) ===
Function dlldeleteobject(gdi_object)
    Local unused_size
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, gdi_object)
    result = CallDLL(sblitzsysdllnamea101b6, "DeleteObjectWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetclientareax @ 0x01e1f0 (240 B) ===
Function dllgetclientareax(hwnd)
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, hwnd)
    result = CallDLL(sblitzsysdllnamea101b6, "GetClientAreaXWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetclientareay @ 0x01e2e0 (240 B) ===
Function dllgetclientareay(hwnd)
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, hwnd)
    result = CallDLL(sblitzsysdllnamea101b6, "GetClientAreaYWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetclientareawidth @ 0x01e3d0 (240 B) ===
Function dllgetclientareawidth(hwnd)
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, hwnd)
    result = CallDLL(sblitzsysdllnamea101b6, "GetClientAreaWidthWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fdllgetclientareaheight @ 0x01e4c0 (240 B) ===
Function dllgetclientareaheight(hwnd)
    Local in_bank
    Local result
    in_bank = CreateBank(4)
    PokeInt(in_bank, 0, hwnd)
    result = CallDLL(sblitzsysdllnamea101b6, "GetClientAreaHeightWrapper", in_bank, 0)
    FreeBank(in_bank)
    Return result
End Function

; === _fpokestring @ 0x01e5b0 (288 B) ===
Function pokestring(bank, str_val$, offset)
    Local i
    For i = 1 To Len(str_val)
        PokeByte(bank, offset, Asc(Mid(str_val, i, 1)))
        offset = offset + 1
    Next
    PokeByte(bank, offset, 0)
    Return 0
End Function

; === _fpeekstring @ 0x01e6d0 (400 B) ===
Function peekstring$(bank, offset)
    Local out_str$
    Local byte_val
    Local i
    out_str = ""
    For i = 0 To BankSize(bank)
        byte_val = PeekByte(bank, offset)
        If byte_val <> 0
            out_str = out_str + Chr(byte_val)
        Else
            Exit
        EndIf
        offset = offset + 1
    Next
    Return out_str
End Function

; === _foutbank @ 0x01e860 (192 B) ===
Function outbank(filename$, bank)
    Local file_handle
    file_handle = WriteFile(filename)
    WriteBytes(bank, file_handle, 0, BankSize(bank))
    CloseFile(file_handle)
    Return
End Function
