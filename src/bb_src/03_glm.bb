; Auto-lifted from vog.exe RT_RCDATA/1111 — module 03_glm (functions 17..20)

; === _fcreateflex @ 0x001990 (96 B) ===
Function createflex(segments, parent)
    Local mesh
    mesh = createflexface(segments, 0, parent)
    Return mesh
End Function

; === _fflexupdate @ 0x0019f0 (608 B) ===
Function flexupdate(mesh)
    Local surf
    Local last_vert
    Local vert_idx
    Local vx#
    Local vy#
    Local vz#
    surf = GetSurface(mesh, 1)
    last_vert = CountVertices(surf) - 1
    For vert_idx = 0 To last_vert
        vx = VertexX(surf, vert_idx)
        vy = 0.0
        vz = VertexZ(surf, vert_idx)
        TFormPoint(vx, vy, vz, mesh, 0)
        vx = TFormedX()
        vy = TFormedY()
        vz = TFormedZ()
        LinePick(vx, (vy + 0.050000001), vz, vx, (vy - 500.0), vz, 0.0)
        vy = PickedY() + 0.0099999998
        TFormPoint(vx, vy, vz, 0, mesh)
        vx = TFormedX()
        vy = TFormedY()
        vz = TFormedZ()
        VertexCoords(surf, vert_idx, vx, vy, vz)
    Next
    Return
End Function

; === _fcreateflexface @ 0x001c50 (736 B) ===
Function createflexface(segments, double_sided, parent)
    Local mesh
    Local surf
    Local start_x
    Local start_z
    Local cell_size#
    Local pos_z#
    Local row
    Local pos_x#
    Local tex_v#
    Local col
    Local tex_u#
    Local v0
    Local v1
    Local v2
    Local v3
    mesh = CreateMesh(parent)
    surf = CreateSurface(mesh, 0)
    start_x = -1090519040
    start_z = start_x
    cell_size = 1.0 / Float(segments)
    pos_z = start_z
    For row = 0 To segments
        pos_x = start_x
        tex_v = Float(row) / Float(segments)
        For col = 0 To segments
            tex_u = Float(col) / Float(segments)
            AddVertex(surf, pos_x, 0.0, pos_z, tex_u, tex_v, 1.0)
            pos_x = pos_x + cell_size
        Next
        pos_z = pos_z + cell_size
    Next
    For row = 0 To segments - 1
        For col = 0 To segments - 1
            v0 = ((segments + 1) * row) + col
            v1 = v0 + 1
            v2 = (((row + 1) * (segments + 1)) + col) + 1
            v3 = v2 - 1
            AddTriangle(surf, v0, v2, v1)
            AddTriangle(surf, v0, v3, v2)
        Next
    Next
    UpdateNormals(mesh)
    If double_sided = 1
        EntityFX(mesh, 16)
    EndIf
    Return mesh
End Function

; === _floadglm @ 0x001f30 (3696 B) ===
Function loadglm(filename$, tex_dir$, max_layers)
    Local file_handle
    Local last_slash
    Local slash_pos
    Local magic$
    Local num_textures
    Local num_surfaces
    Local textures[31]
    Local i
    Local tex_name$
    Local flags
    Local layer_tex_idx[5]
    Local layer_blend[5]
    Local layer_uv_set[5]
    Local mesh
    Local num_layers
    Local j
    Local shininess#
    Local transparency#
    Local num_verts
    Local num_tris
    Local brush
    Local surf
    Local tex_u#[3]
    Local tex_v#[3]
    Local vert_idx
    Local vx#
    Local vy#
    Local vz#
    Local vert
    Local tri_idx
    Local tri_v0
    Local tri_v1
    Local tri_v2
    file_handle = ReadFile(filename)
    If file_handle = 0
        Return 0
    EndIf
    If Len(tex_dir) < 1
        last_slash = 1
        Repeat
            slash_pos = Instr(filename, "\", (last_slash + 1))
            If slash_pos > 0
                last_slash = slash_pos
                tex_dir = Mid(tex_dir, (slash_pos + 1), -1)
            Else
                Exit
            EndIf
        Forever
        tex_dir = Mid(filename, 1, last_slash)
    EndIf
    t_7 = Chr(ReadByte(file_handle))
    t_10 = t_7 + Chr(ReadByte(file_handle))
    magic = t_10 + Chr(ReadByte(file_handle))
    If magic <> "GLM"
        CloseFile(file_handle)
        Return 0
    EndIf
    ReadByte(file_handle)
    If ReadInt(file_handle) <> 1
        CloseFile(file_handle)
        Return 0
    EndIf
    num_textures = ReadInt(file_handle)
    num_surfaces = ReadInt(file_handle)
    ClearTextureFilters()
    For i = 0 To num_textures - 1
        tex_name = ReadString(file_handle)
        flags = 9
        If Instr(Upper(tex_name), "TGA", 1) <> 0
            flags = 11
        EndIf
        textures(i) = LoadTexture((tex_dir + tex_name), flags)
    Next
    mesh = CreateMesh(0)
    For i = 0 To num_surfaces - 1
        num_layers = ReadInt(file_handle)
        If num_layers > max_layers
            num_layers = max_layers
        EndIf
        If ((i = 9) Or (i = 10)) <> 0
            num_layers = 1
        EndIf
        For j = 0 To 3
            layer_tex_idx(j) = ReadInt(file_handle)
        Next
        For j = 0 To 3
            layer_blend(j) = ReadInt(file_handle)
        Next
        For j = 0 To 3
            layer_uv_set(j) = ReadInt(file_handle)
        Next
        flags = ReadInt(file_handle)
        shininess = ReadFloat(file_handle)
        transparency = ReadFloat(file_handle)
        num_verts = ReadInt(file_handle)
        num_tris = ReadInt(file_handle)
        brush = CreateBrush(255.0, 255.0, 255.0)
        For j = 0 To num_layers - 1
            If layer_blend(j) = 4
                ScaleTexture(textures(layer_tex_idx(j)), 0.02, 0.02)
                layer_blend(j) = 2
            EndIf
            TextureCoords(textures(layer_tex_idx(j)), layer_uv_set(j))
            TextureBlend(textures(layer_tex_idx(j)), layer_blend(j))
            BrushTexture(brush, textures(layer_tex_idx(j)), 0, j)
        Next
        BrushAlpha(brush, 1.0 - transparency)
        BrushShininess(brush, shininess)
        surf = CreateSurface(mesh, brush)
        For vert_idx = 0 To num_verts - 1
            vx = ReadFloat(file_handle)
            vy = ReadFloat(file_handle)
            vz = ReadFloat(file_handle)
            vert = AddVertex(surf, vx, vy, vz, 0.0, 0.0, 1.0)
            For j = 0 To 1
                tex_u(j) = ReadFloat(file_handle)
            Next
            For j = 0 To 1
                tex_v(j) = ReadFloat(file_handle)
            Next
            For j = 0 To 1
                VertexTexCoords(surf, vert, tex_u(j), tex_v(j), 0.0, j)
            Next
        Next
        For tri_idx = 0 To num_tris - 1
            tri_v0 = ReadInt(file_handle)
            tri_v1 = ReadInt(file_handle)
            tri_v2 = ReadInt(file_handle)
            AddTriangle(surf, tri_v0, tri_v1, tri_v2)
        Next
        FreeBrush(brush)
    Next
    For i = 0 To num_textures - 1
        FreeTexture(textures(i))
    Next
    CloseFile(file_handle)
    UpdateNormals(mesh)
    Return mesh
End Function
