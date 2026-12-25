; Auto-lifted from vog.exe RT_RCDATA/1111 — module 09_soundsys (functions 141..166)

; === _fstartgchannel @ 0x014620 (544 B) ===
Function startgchannel(snd.sound*, chn.soundchannel*, entity, priority#, volume#, pan#, pitch)
    If ((entity <> 0) And snd\is_3d) <> 0
        chn\channel_handle = EmitSound(snd\sound_handle, entity)
    Else
        chn\channel_handle = PlaySound(snd\sound_handle)
    EndIf
    If chn\channel_handle <> 0
        chn\priority = priority
        chn\volume = volume
        ChannelVolume(chn\channel_handle, (g_sound\master_volume * snd\group\volume) * volume)
        If pan <> 0.0
            ChannelPan(chn\channel_handle, pan)
        EndIf
        If pitch <> 0
            ChannelPitch(chn\channel_handle, pitch)
            chn\pitch = pitch
        EndIf
        chn\sound = snd
        g_sound\channel_count = g_sound\channel_count + 1
    EndIf
    Return
End Function

; === _fhaltgchannel @ 0x014840 (192 B) ===
Function haltgchannel(chn.soundchannel*)
    If chn\channel_handle <> 0
        StopChannel(chn\channel_handle)
        chn\channel_handle = 0
        chn\sound = Null
        Delete chn
        g_sound\channel_count = g_sound\channel_count - 1
    EndIf
    Return 0
End Function

; === _finitializesoundsys @ 0x014900 (528 B) ===
Function initializesoundsys(test_file$)
    Local group_idx
    If testsoundsys(test_file) <> 0
        g_sound\enabled = 1
        g_sound\available = 1
        g_sound\master_volume = 1.0
        g_sound\channel_count = 0
        g_sound\music_enabled = 1
        g_sound\music_volume = 1.0
        g_sound\init_time_ms = MilliSecs()
        For group_idx = 1 To 2
            g_sound\groups(group_idx) = New soundgroup
            g_sound\groups(group_idx)\volume = 1.0
            g_sound\groups(group_idx)\enabled = 1
        Next
        Return 1
    EndIf
    g_sound\enabled = 0
    g_sound\available = 0
    Return 0
End Function

; === _ftestsoundsys @ 0x014b10 (176 B) ===
Function testsoundsys(test_file$)
    Local snd_handle
    snd_handle = LoadSound(test_file)
    If snd_handle <> 0
        FreeSound(snd_handle)
        Return 1
    EndIf
    Return 0
End Function

; === _fupdatesoundssys @ 0x014bc0 (304 B) ===
Function updatesoundssys.Object()
    Local chn.soundchannel*
    For chn = Each soundchannel
        If chn\channel_handle <> 0
            If ChannelPlaying(chn\channel_handle) = 0
                haltgchannel(chn)
            EndIf
        EndIf
    Next
    If ChannelPlaying(g_sound\music_channel) = 0
        g_sound\music_channel = 0
    EndIf
    Return Null
End Function

; === _fsoundsysvolume @ 0x014cf0 (464 B) ===
Function soundsysvolume(volume#)
    Local chn.soundchannel*
    g_sound\master_volume = volume
    For chn = Each soundchannel
        If chn\channel_handle <> 0
            If ChannelPlaying(chn\channel_handle) <> 0
                ChannelVolume(chn\channel_handle, (g_sound\master_volume * chn\sound\group\volume) * chn\volume)
            EndIf
        EndIf
    Next
    If g_sound\music_channel <> 0
        ChannelVolume(g_sound\music_channel, g_sound\master_volume * g_sound\music_volume)
    EndIf
    Return
End Function

; === _fsoundsysoff @ 0x014ec0 (224 B) ===
Function soundsysoff()
    Local chn.soundchannel*
    g_sound\enabled = 0
    For chn = Each soundchannel
        If chn\channel_handle <> 0
            haltgchannel(chn)
        EndIf
    Next
    stopgmusic()
    Return
End Function

; === _fsoundsyson @ 0x014fa0 (80 B) ===
Function soundsyson()
    If g_sound\available <> 0
        g_sound\enabled = 1
    EndIf
    Return 0
End Function

; === _fgsoundgroupvolume @ 0x014ff0 (544 B) ===
Function gsoundgroupvolume(group_id, volume#)
    Local grp.soundgroup*
    Local chn.soundchannel*
    grp = g_sound\groups(group_id)
    If grp <> Null
        grp\volume = volume
        For chn = Each soundchannel
            If chn\channel_handle <> 0
                If ((chn\sound\group = grp) And ChannelPlaying(chn\channel_handle)) <> 0
                    ChannelVolume(chn\channel_handle, (g_sound\master_volume * chn\sound\group\volume) * chn\volume)
                EndIf
            EndIf
        Next
    EndIf
    Return
End Function

; === _fgsoundgroupoff @ 0x015210 (384 B) ===
Function gsoundgroupoff(group_id)
    Local grp.soundgroup*
    Local chn.soundchannel*
    grp = g_sound\groups(group_id)
    If grp <> Null
        grp\enabled = 0
        For chn = Each soundchannel
            If chn\channel_handle <> 0
                If chn\sound\group = grp
                    haltgchannel(chn)
                EndIf
            EndIf
        Next
    EndIf
    Return
End Function

; === _fgsoundgroupon @ 0x015390 (208 B) ===
Function gsoundgroupon(group_id)
    Local grp.soundgroup*
    If g_sound\enabled <> 0
        grp = g_sound\groups(group_id)
        If grp <> Null
            grp\enabled = 1
        EndIf
    EndIf
    Return 0
End Function

; === _floadgsound @ 0x015460 (464 B) ===
Function loadgsound(filename$, is_3d, group_id)
    Local snd_handle
    Local snd.sound*
    If is_3d <> 0
        snd_handle = Load3DSound(filename)
    Else
        snd_handle = LoadSound(filename)
    EndIf
    If snd_handle <> 0
        snd = New sound
        snd\sound_handle = snd_handle
        snd\is_3d = is_3d
        snd\group = g_sound\groups(group_id)
        snd\filename = filename
        Return Handle(snd)
    EndIf
    Return 0
End Function

; === _fplaygsound @ 0x015630 (720 B) ===
Function playgsound(sound_handle, entity, priority#, volume#, pan#, pitch)
    Local snd.sound*
    Local started
    Local chn.soundchannel*
    If g_sound\enabled = 0
        Return 0
    EndIf
    snd = Object.sound(sound_handle)
    If snd <> Null
        If snd\group\enabled = 0
            Return 0
        EndIf
        started = 0
        If g_sound\channel_count < 16
            chn = New soundchannel
            startgchannel(snd, chn, entity, priority, volume, pan, pitch)
            started = 1
        ElseIf started = 0
            For chn = Each soundchannel
                If chn\priority < priority
                    haltgchannel(chn)
                    startgchannel(snd, chn, entity, priority, volume, pan, pitch)
                    started = 1
                    Exit
                EndIf
            Next
        EndIf
        If started <> 0
            Return Handle(chn)
        EndIf
    EndIf
    Return 0
End Function

; === _floopgsound @ 0x015900 (208 B) ===
Function loopgsound(sound_handle)
    Local snd.sound*
    snd = Object.sound(sound_handle)
    If snd <> Null
        If snd\sound_handle <> 0
            LoopSound(snd\sound_handle)
        EndIf
    EndIf
    Return 0
End Function

; === _ffreegsound @ 0x0159d0 (400 B) ===
Function freegsound(sound_handle)
    Local snd.sound*
    Local chn.soundchannel*
    snd = Object.sound(sound_handle)
    If snd <> Null
        If snd\sound_handle <> 0
            For chn = Each soundchannel
                If chn\sound = snd
                    haltgchannel(chn)
                EndIf
            Next
            FreeSound(snd\sound_handle)
            Delete snd
        EndIf
    EndIf
    Return 0
End Function

; === _fplaygmusic @ 0x015b60 (304 B) ===
Function playgmusic(filename$, volume#)
    stopgmusic()
    If (g_sound\enabled And g_sound\music_enabled) <> 0
        g_sound\music_channel = PlayMusic(filename)
        If g_sound\music_channel <> 0
            g_sound\music_volume = volume
            ChannelVolume(g_sound\music_channel, g_sound\master_volume * g_sound\music_volume)
        EndIf
    EndIf
    Return 0
End Function

; === _fstopgmusic @ 0x015c90 (112 B) ===
Function stopgmusic()
    If g_sound\music_channel <> 0
        StopChannel(g_sound\music_channel)
        g_sound\music_channel = 0
    EndIf
    Return 0
End Function

; === _fgmusicvolume @ 0x015d00 (160 B) ===
Function gmusicvolume(volume#)
    If g_sound\music_channel <> 0
        g_sound\music_volume = volume
        ChannelVolume(g_sound\music_channel, g_sound\master_volume * g_sound\music_volume)
    EndIf
    Return
End Function

; === _fstopgchannel @ 0x015da0 (192 B) ===
Function stopgchannel(channel_handle)
    Local chn.soundchannel*
    chn = Object.soundchannel(channel_handle)
    If chn <> Null
        haltgchannel(chn)
    EndIf
    Return 0
End Function

; === _fpausegchannel @ 0x015e60 (208 B) ===
Function pausegchannel(channel_handle)
    Local chn.soundchannel*
    chn = Object.soundchannel(channel_handle)
    If chn <> Null
        If chn\channel_handle <> 0
            PauseChannel(chn\channel_handle)
        EndIf
    EndIf
    Return
End Function

; === _fgchannelvolume @ 0x015f30 (384 B) ===
Function gchannelvolume(channel_handle, volume#)
    Local chn.soundchannel*
    chn = Object.soundchannel(channel_handle)
    If chn <> Null
        If ((chn\channel_handle <> 0) And (chn\volume <> volume)) <> 0
            chn\volume = volume
            ChannelVolume(chn\channel_handle, (g_sound\master_volume * chn\sound\group\volume) * chn\volume)
        EndIf
    EndIf
    Return 0
End Function

; === _fgchannelpitch @ 0x0160b0 (240 B) ===
Function gchannelpitch(channel_handle, pitch)
    Local chn.soundchannel*
    chn = Object.soundchannel(channel_handle)
    If chn <> Null
        If chn\channel_handle <> 0
            chn\pitch = pitch
            ChannelPitch(chn\channel_handle, pitch)
        EndIf
    EndIf
    Return
End Function

; === _fgchannelrelpitch @ 0x0161a0 (272 B) ===
Function gchannelrelpitch(channel_handle, pitch_scale#)
    Local chn.soundchannel*
    chn = Object.soundchannel(channel_handle)
    If chn <> Null
        If chn\channel_handle <> 0
            If chn\pitch <> 0
                ChannelPitch(chn\channel_handle, Int((Float(chn\pitch) * pitch_scale)))
            EndIf
        EndIf
    EndIf
    Return 0
End Function

; === _fgchannelpan @ 0x0162b0 (224 B) ===
Function gchannelpan(channel_handle, pan#)
    Local chn.soundchannel*
    chn = Object.soundchannel(channel_handle)
    If chn <> Null
        If chn\channel_handle <> 0
            ChannelPan(chn\channel_handle, pan)
        EndIf
    EndIf
    Return
End Function

; === _fgchannelpriority @ 0x016390 (176 B) ===
Function gchannelpriority(channel_handle, priority#)
    Local chn.soundchannel*
    chn = Object.soundchannel(channel_handle)
    If chn <> Null
        chn\priority = priority
    EndIf
    Return
End Function

; === _fgchannelplaying @ 0x016440 (176 B) ===
Function gchannelplaying(channel_handle)
    Local chn.soundchannel*
    chn = Object.soundchannel(channel_handle)
    If chn <> Null
        Return 1
    EndIf
    Return 0
End Function
