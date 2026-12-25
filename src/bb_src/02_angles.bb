; Auto-lifted from vog.exe RT_RCDATA/1111 — module 02_angles (functions 8..16)

; === _fcreateangles @ 0x0011c0 (144 B) ===
Function createangles.tangles*()
    Local angles.tangles*
    angles = New tangles
    Return angles
End Function

; === _ffreeangles @ 0x001250 (48 B) ===
Function freeangles(angles.tangles*)
    Delete angles
    Return
End Function

; === _fanglescontrolpoints @ 0x001280 (112 B) ===
Function anglescontrolpoints(angles.tangles*, point_idx, x#, y#, z#)
    angles\x(point_idx) = x
    angles\y(point_idx) = y
    angles\z(point_idx) = z
    Return
End Function

; === _fcurveangle @ 0x0012f0 (784 B) ===
Function curveangle#(start_angle#, end_angle#, factor#)
    Local delta#
    delta = Sqr(((end_angle - start_angle) * (end_angle - start_angle)))
    If Abs(delta) < 0.0099999998
        Return start_angle
    EndIf
    If end_angle > start_angle
        If delta > 180.0
            delta = 360.0 - delta
            start_angle = start_angle - (delta * factor)
            If start_angle < -180.0
                start_angle = start_angle + 360.0
            EndIf
        Else
            start_angle = (delta * factor) + start_angle
            If start_angle > 180.0
                start_angle = start_angle - 360.0
            EndIf
        EndIf
    ElseIf delta > 180.0
        delta = 360.0 - delta
        start_angle = (delta * factor) + start_angle
        If start_angle > 180.0
            start_angle = start_angle - 360.0
        EndIf
    Else
        start_angle = start_angle - (delta * factor)
        If start_angle < -180.0
            start_angle = start_angle + 360.0
        EndIf
    EndIf
    Return start_angle
End Function

; === _fanglediff @ 0x001600 (400 B) ===
Function anglediff#(from_angle#, to_angle#)
    Local diff#
    diff = Sqr(((to_angle - from_angle) * (to_angle - from_angle)))
    If Abs(diff) < 0.0099999998
        Return 0.0
    EndIf
    If to_angle > from_angle
        If diff > 180.0
            diff = -(360.0 - diff)
        EndIf
    ElseIf diff > 180.0
        diff = 360.0 - diff
    Else
        diff = -diff
    EndIf
    Return diff
End Function

; === _fanglesinterpolate @ 0x001790 (368 B) ===
Function anglesinterpolate(angles.tangles*, factor#)
    If factor > 1.0
        factor = 1.0
    EndIf
    If factor < 0.0
        factor = 0.0
    EndIf
    anglesix = curveangle(angles\x(0), angles\x(1), factor)
    anglesiy = curveangle(angles\y(0), angles\y(1), factor)
    anglesiz = curveangle(angles\z(0), angles\z(1), factor)
    Return
End Function

; === _fanglesx @ 0x001900 (48 B) ===
Function anglesx#()
    Return anglesix
End Function

; === _fanglesy @ 0x001930 (48 B) ===
Function anglesy#()
    Return anglesiy
End Function

; === _fanglesz @ 0x001960 (48 B) ===
Function anglesz#()
    Return anglesiz
End Function
