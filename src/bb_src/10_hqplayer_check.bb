; Auto-lifted from vog.exe RT_RCDATA/1111 — module 10_hqplayer_check (functions 167..174)

; === _fpleasewait @ 0x0164f0 (160 B) ===
Function pleasewait(seconds)
    Local start_ms
    start_ms = MilliSecs()
    While MilliSecs() < ((seconds * 1000) + start_ms)
        If KeyHit(1) <> 0
            Return 1
        EndIf
        If KeyHit(57) <> 0
            Return 0
        EndIf
    Wend
    Return 0
End Function

; === _fhqplayer_play @ 0x016590 (6912 B) ===
Function hqplayer_play(script_file$)
    Local file_handle
    Local font_handle
    Local sound_dir$
    Local gfx_dir$
    Local unused_dir$
    Local text_case
    Local text_str$
    Local root_dir$
    Local line_str$
    Local cmd$
    Local cmd_sel$
    Local origin_x
    Local origin_y
    Local bgm_channel
    Local case_sel
    Local saved_dir$
    Local cur_img.hqimage*
    Local cur_snd.hqsound*
    Local cur_txt.hqtext*
    file_handle = ReadFile(script_file)
    If file_handle = 0
        glruntimeerror(("Script Not Found: " + script_file))
        Return 0
    EndIf
    font_handle = 0
    sound_dir = ""
    gfx_dir = ""
    unused_dir = ""
    text_case = 0
    text_str = ""
    g_hq_exitnow = 0
    root_dir = ""
    While (((Eof(file_handle) = 0) And (KeyHit(1) = 0)) And (g_hq_exitnow = 0)) <> 0
        line_str = ReadLine(file_handle)
        If Left(line_str, 1) <> "!"
            If Instr(line_str, "|", 1) = 0
                CloseFile(file_handle)
                glruntimeerror(("Script Error: " + line_str))
                Return 0
            EndIf
            parsestring(line_str, "|")
            cmd = Upper(gparsedstr(0))
            cmd_sel = cmd
            Select cmd_sel
                Case "ROOT"
                    root_dir = gparsedstr(1)
                Case "PGFX"
                    gfx_dir = gparsedstr(1)
                Case "PSND"
                    sound_dir = gparsedstr(1)
                Case "SIZE"
                    g_hq_width = Int(gparsedstr(1))
                    g_hq_height = Int(gparsedstr(2))
                    If g_hq_width <> GraphicsWidth()
                        origin_x = (GraphicsWidth() - g_hq_width) Sar 1
                        origin_y = (GraphicsHeight() - g_hq_height) Sar 1
                        Origin(origin_x, origin_y)
                    EndIf
                Case "BGM"
                    bgm_channel = PlayMusic(((root_dir + sound_dir) + gparsedstr(1)))
                    If bgm_channel = 0
                        glruntimeerror((((("BGM not found: " + gparsedstr(1)) + " (") + Str(bgm_channel)) + ") "))
                        Return 0
                    EndIf
                    ChannelVolume(bgm_channel, Float(gparsedstr(2)))
                Case "WAIT"
                    g_hq_exitnow = pleasewait(Int(gparsedstr(1)))
                Case "PLAY"
                    If g_hq_sound <> 0
                        If hqplayer_sound(root_dir, Int(gparsedstr(1)), sound_dir, gparsedstr(2), Int(gparsedstr(3)), Float(gparsedstr(4)), Int(gparsedstr(5))) = 0
                            g_hq_exitnow = pleasewait(Int(gparsedstr(6)))
                        EndIf
                    Else
                        g_hq_exitnow = pleasewait(Int(gparsedstr(6)))
                    EndIf
                Case "IMG"
                    hqplayer_image(root_dir, Int(gparsedstr(1)), Int(gparsedstr(2)), Int(gparsedstr(3)), gfx_dir, gparsedstr(4))
                Case "CASE"
                    text_case = Int(gparsedstr(1))
                Case "TEXT"
                    If g_hq_subtitle <> 0
                        case_sel = text_case
                        Select case_sel
                            Case 0
                                text_str = gparsedstr(4)
                            Case 1
                                text_str = Lower(gparsedstr(4))
                            Case 2
                                text_str = Upper(gparsedstr(4))
                        End Select
                        hqplayer_text(Int(gparsedstr(1)), Int(gparsedstr(2)), Int(gparsedstr(3)), text_str, Int(gparsedstr(5)))
                    EndIf
                Case "RGB"
                    Color(Int(gparsedstr(1)), Int(gparsedstr(2)), Int(gparsedstr(3)))
                Case "FONT"
                    saved_dir = CurrentDir()
                    ChangeDir((CurrentDir() + root_dir) + gparsedstr(1))
                    font_handle = LoadFont(gparsedstr(2), Int(gparsedstr(3)), Int(gparsedstr(4)), Int(gparsedstr(5)), Int(gparsedstr(6)))
                    ChangeDir(saved_dir)
                    If font_handle = 0
                        glruntimeerror((((("Font not found: " + gparsedstr(1)) + " (") + Str(font_handle)) + ") "))
                        Return 0
                    EndIf
                    SetFont(font_handle)
            End Select
        EndIf
        hqupdate()
    Wend
    CloseFile(file_handle)
    For cur_img = Each hqimage
        FreeImage(cur_img\image_handle)
        Delete cur_img
    Next
    For cur_snd = Each hqsound
        FreeSound(cur_snd\sound_handle)
        Delete cur_snd
    Next
    For cur_txt = Each hqtext
        Delete cur_txt
    Next
    If font_handle <> 0
        FreeFont(font_handle)
    EndIf
    If bgm_channel <> 0
        StopChannel(bgm_channel)
        FreeSound(bgm_channel)
    EndIf
    Origin(0, 0)
    Return 1
End Function

; === _fhqupdate @ 0x018090 (448 B) ===
Function hqupdate()
    Local cur_img.hqimage*
    Local cur_txt.hqtext*
    Cls()
    For cur_img = Each hqimage
        DrawBlock(cur_img\image_handle, cur_img\x, cur_img\y, 0)
    Next
    For cur_txt = Each hqtext
        Text(cur_txt\x, cur_txt\y, cur_txt\content, cur_txt\center_x, 0)
    Next
    Flip(1)
    Return 0
End Function

; === _fisspecialcommand @ 0x018250 (320 B) ===
Function isspecialcommand(cmd_str$)
    If ((cmd_str = "#") Or (cmd_str = "=")) <> 0
        Return 1
    EndIf
    Return 0
End Function

; === _fhqplayer_sound @ 0x018390 (1696 B) ===
Function hqplayer_sound(root_dir$, sound_id, sound_dir$, filename$, loop_flag, volume#, wait_done)
    Local handled
    Local full_path$
    Local snd_handle
    Local cur_snd.hqsound*
    handled = isspecialcommand(filename)
    If handled = 0
        If Instr(filename, "\", 1) <> 0
            full_path = root_dir + filename
        Else
            full_path = (root_dir + sound_dir) + filename
        EndIf
        snd_handle = LoadSound(full_path)
        If snd_handle = 0
            Return 0
        EndIf
    EndIf
    For cur_snd = Each hqsound
        If cur_snd\id = sound_id
            handled = 1
            If filename = "#"
                FreeSound(cur_snd\sound_handle)
                Delete cur_snd
                Return 1
            EndIf
            If filename <> "="
                FreeSound(cur_snd\sound_handle)
                cur_snd\sound_handle = snd_handle
                If loop_flag <> 0
                    LoopSound(cur_snd\sound_handle)
                EndIf
            EndIf
            cur_snd\channel_handle = PlaySound(cur_snd\sound_handle)
            ChannelVolume(cur_snd\channel_handle, cur_snd\volume)
            If wait_done <> 0
                While ChannelPlaying(cur_snd\channel_handle) <> 0
                    If KeyHit(1) <> 0
                        g_hq_exitnow = 1
                        Return 1
                    EndIf
                Wend
            EndIf
            Return 1
        EndIf
    Next
    If handled = 0
        cur_snd = New hqsound
        cur_snd\id = sound_id
        cur_snd\sound_handle = snd_handle
        If loop_flag <> 0
            LoopSound(cur_snd\sound_handle)
        EndIf
        cur_snd\channel_handle = PlaySound(cur_snd\sound_handle)
        cur_snd\volume = volume
        ChannelVolume(cur_snd\channel_handle, cur_snd\volume)
        If wait_done <> 0
            While ChannelPlaying(cur_snd\channel_handle) <> 0
                If KeyHit(1) <> 0
                    g_hq_exitnow = 1
                    Return 1
                EndIf
            Wend
        EndIf
    EndIf
    Return 1
End Function

; === _fhqplayer_image @ 0x018a30 (1200 B) ===
Function hqplayer_image(root_dir$, image_id, x, y, gfx_dir$, filename$)
    Local handled
    Local img_handle
    Local cur_img.hqimage*
    handled = isspecialcommand(filename)
    If handled = 0
        img_handle = LoadImage(((root_dir + gfx_dir) + filename))
        If img_handle = 0
            glruntimeerror((((("Image not found: " + filename) + " (") + Str(img_handle)) + ") "))
            Return 0
        EndIf
    EndIf
    For cur_img = Each hqimage
        If cur_img\id = image_id
            handled = 1
            If filename = "#"
                FreeImage(cur_img\image_handle)
                Delete cur_img
                Return 0
            EndIf
            If filename <> "="
                FreeImage(cur_img\image_handle)
                cur_img\image_handle = img_handle
            EndIf
            cur_img\x = x
            cur_img\y = y
            Return 0
        EndIf
    Next
    If handled = 0
        cur_img = New hqimage
        cur_img\id = image_id
        cur_img\image_handle = img_handle
        cur_img\x = x
        cur_img\y = y
    EndIf
    Return 0
End Function

; === _fhqplayer_text @ 0x018ee0 (912 B) ===
Function hqplayer_text(text_id, x, y, content$, center_x)
    Local handled
    Local cur_txt.hqtext*
    handled = isspecialcommand(content)
    For cur_txt = Each hqtext
        If cur_txt\id = text_id
            handled = 1
            If content = "#"
                Delete cur_txt
                Return 0
            EndIf
            If content <> "="
                cur_txt\content = content
            EndIf
            cur_txt\center_x = center_x
            If center_x <> 0
                cur_txt\x = (GraphicsWidth() Sar 1) - ((GraphicsWidth() - g_hq_width) Sar 1)
            Else
                cur_txt\x = x
            EndIf
            cur_txt\y = y
            Return 0
        EndIf
    Next
    If handled = 0
        cur_txt = New hqtext
        cur_txt\id = text_id
        cur_txt\content = content
        cur_txt\center_x = center_x
        If center_x <> 0
            cur_txt\x = (GraphicsWidth() Sar 1) - ((GraphicsWidth() - g_hq_width) Sar 1)
        Else
            cur_txt\x = x
        EndIf
        cur_txt\y = y
    EndIf
    Return 0
End Function

; === _ffilesize_checklist @ 0x019270 (848 B) ===
Function filesize_checklist(base_dir$)
    Local rel_path$
    Local expected_hex$
    If base_dir <> ""
        If Right(base_dir, 1) <> "\"
            base_dir = base_dir + "\"
        EndIf
    EndIf
    Restore BB_DATA_FILESIZE_CHECKLIST
    Repeat
        rel_path = ReadStrData$()
        If Lower(rel_path) = "#end#"
            Return 1
        EndIf
        expected_hex = ReadStrData$()
        If expected_hex <> Hex(FileSize((base_dir + rel_path)))
            Return 0
        EndIf
    Forever
End Function
