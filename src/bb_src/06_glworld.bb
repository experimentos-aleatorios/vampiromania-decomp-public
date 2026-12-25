; Auto-lifted from vog.exe RT_RCDATA/1111 — module 06_glworld (functions 80..119)

; === _fglwsetfile @ 0x00b430 (48 B) ===
Function glwsetfile(file_handle)
    glw_tos = 0
    glw_file = file_handle
    Return 0
End Function

; === _fglwreadbyte @ 0x00b460 (64 B) ===
Function glwreadbyte()
    Return ReadByte(glw_file)
End Function

; === _fglwreadint @ 0x00b4a0 (64 B) ===
Function glwreadint()
    Return ReadInt(glw_file)
End Function

; === _fglwreadfloat @ 0x00b4e0 (64 B) ===
Function glwreadfloat#()
    Return ReadFloat(glw_file)
End Function

; === _fglwreadstring @ 0x00b520 (256 B) ===
Function glwreadstring$()
    Local byte_val
    Local result$
    Repeat
        byte_val = glwreadbyte()
        If byte_val = 0
            Return result
        EndIf
        result = result + Chr(byte_val)
    Forever
End Function

; === _fglwreadchunk @ 0x00b620 (352 B) ===
Function glwreadchunk$()
    Local i
    Local tag$
    Local chunk_size
    For i = 1 To 4
        tag = tag + Chr(glwreadbyte())
    Next
    chunk_size = ReadInt(glw_file)
    glw_tos = glw_tos + 1
    glw_stack(glw_tos) = FilePos(glw_file) + chunk_size
    Return tag
End Function

; === _fglwexitchunk @ 0x00b780 (80 B) ===
Function glwexitchunk()
    SeekFile(glw_file, glw_stack(glw_tos))
    glw_tos = glw_tos - 1
    Return
End Function

; === _fglwchunksize @ 0x00b7d0 (96 B) ===
Function glwchunksize()
    Return glw_stack(glw_tos) - FilePos(glw_file)
End Function

; === _fglwwritebyte @ 0x00b830 (64 B) ===
Function glwwritebyte(byte_val)
    WriteByte(glw_file, byte_val)
    Return
End Function

; === _fglwwriteint @ 0x00b870 (64 B) ===
Function glwwriteint(int_val)
    WriteInt(glw_file, int_val)
    Return 0
End Function

; === _fglwwritefloat @ 0x00b8b0 (64 B) ===
Function glwwritefloat(float_val#)
    WriteFloat(glw_file, float_val)
    Return
End Function

; === _fglwwritestring @ 0x00b8f0 (288 B) ===
Function glwwritestring(str_val$)
    Local i
    Local byte_val
    For i = 1 To Len(str_val)
        byte_val = Asc(Mid(str_val, i, 1))
        glwwritebyte(byte_val)
        If byte_val = 0
            Return 0
        EndIf
    Next
    glwwritebyte(0)
    Return 0
End Function

; === _fglwbeginchunk @ 0x00ba10 (256 B) ===
Function glwbeginchunk(tag$)
    Local i
    glw_tos = glw_tos + 1
    For i = 1 To 4
        glwwritebyte(Asc(Mid(tag, i, 1)))
    Next
    glwwriteint(0)
    glw_stack(glw_tos) = FilePos(glw_file)
    Return
End Function

; === _fglwendchunk @ 0x00bb10 (192 B) ===
Function glwendchunk()
    Local end_pos
    end_pos = FilePos(glw_file)
    SeekFile(glw_file, (glw_stack(glw_tos) - 4))
    glwwriteint((end_pos - glw_stack(glw_tos)))
    SeekFile(glw_file, end_pos)
    glw_tos = glw_tos - 1
    Return
End Function

; === _floadglworld @ 0x00bbd0 (1168 B) ===
Function loadglworld.glworld*(filename$)
    Local file_handle
    Local saved_dir$
    Local world.glworld*
    Local version
    Local major_ver
    Local minor_ver
    Local major_sel
    Local cur_mesh.gmesh*
    Local next_mesh.gmesh*
    file_handle = ReadFile(filename)
    glwsetfile(file_handle)
    saved_dir = CurrentDir()
    ChangeDir(bbgetdir(filename))
    world = Null
    If glwreadchunk() = "GLWF"
        world = New glworld
        gcurglworld = world
        world\env = New genv
        version = glwreadint()
        major_ver = version / 100
        minor_ver = version Mod 100
        major_sel = major_ver
        If major_sel <> 1
        Else
            readglwchunks(minor_ver)
        EndIf
        glwexitchunk()
        world\camera = CreateCamera(0)
        applygenv()
        world\filename = filename
    EndIf
    CloseFile(file_handle)
    cur_mesh = g_otempmeshes
    next_mesh = Null
    While cur_mesh <> Null
        next_mesh = cur_mesh\next_mesh
        If ((cur_mesh\mesh_type = 0) Or (cur_mesh\mesh_type = 2)) <> 0
            FreeEntity(cur_mesh\entity)
        EndIf
        Delete cur_mesh
        cur_mesh = next_mesh
    Wend
    ChangeDir(saved_dir)
    Return world
End Function

; === _ffreeglworld @ 0x00c060 (176 B) ===
Function freeglworld(world.glworld*)
    freeglworldentitites(world)
    If world\env\skybox_entity <> 0
        FreeEntity(world\env\skybox_entity)
    EndIf
    Delete world\env
    FreeEntity(world\camera)
    Return
End Function

; === _ffreeglworldentitites @ 0x00c110 (480 B) ===
Function freeglworldentitites(world.glworld*)
    Local cur_ent.gentity*
    Local next_ent.gentity*
    cur_ent = world\entities
    While cur_ent <> Null
        EntityParent(cur_ent\entity, 0, 1)
        cur_ent = cur_ent\next_entity
    Wend
    cur_ent = world\entities
    next_ent = Null
    While cur_ent <> Null
        next_ent = cur_ent\next_entity
        glworldfreeentity(cur_ent)
        Delete cur_ent
        cur_ent = next_ent
    Wend
    Return 0
End Function

; === _fglworldfreeentity @ 0x00c2f0 (640 B) ===
Function glworldfreeentity(gent.gentity*)
    Local cur_frame.gentframe*
    Local next_frame.gentframe*
    Local cur_field.gentfield*
    Local next_field.gentfield*
    EntityParent(gent\entity, 0, 1)
    FreeEntity(gent\entity)
    Delete gent\base_frame
    cur_frame = gent\keyframes
    While cur_frame <> Null
        next_frame = cur_frame\next_frame
        Delete cur_frame
        cur_frame = next_frame
    Wend
    cur_field = gent\fields
    While cur_field <> Null
        next_field = cur_field\next_field
        Delete cur_field
        cur_field = next_field
    Wend
    Delete gent\user_data
    Return 0
End Function

; === _freadglwchunks @ 0x00c570 (3472 B) ===
Function readglwchunks(minor_ver)
    Local saved_indent$
    Local indent$
    Local tag$
    Local tag_sel$
    Local keyframe.gentframe*
    Local tail_frame.gentframe*
    Local fld.gentfield*
    Local tail_field.gentfield*
    saved_indent = indent
    indent = indent + " "
    While glwchunksize() <> 0
        tag = glwreadchunk()
        tag_sel = tag
        Select tag_sel
            Case "ENVI"
            Case "AMBL"
                gcurglworld\env\ambient_r = glwreadfloat()
                gcurglworld\env\ambient_g = glwreadfloat()
                gcurglworld\env\ambient_b = glwreadfloat()
            Case "SKYB"
                gcurglworld\env\skybox_enabled = glwreadbyte()
                gcurglworld\env\skybox_path = glwreadstring()
                gcurglworld\env\skybox_scale = glwreadfloat()
                gcurglworld\env\skybox_offset_y = glwreadfloat()
            Case "CAME"
                gcurglworld\env\cls_r = glwreadfloat()
                gcurglworld\env\cls_g = glwreadfloat()
                gcurglworld\env\cls_b = glwreadfloat()
                gcurglworld\env\cam_near = glwreadfloat()
                gcurglworld\env\cam_far = glwreadfloat()
            Case "FOGP"
                gcurglworld\env\fog_mode = glwreadbyte()
                gcurglworld\env\fog_r = glwreadfloat()
                gcurglworld\env\fog_g = glwreadfloat()
                gcurglworld\env\fog_b = glwreadfloat()
                gcurglworld\env\fog_near = glwreadfloat()
                gcurglworld\env\fog_far = glwreadfloat()
            Case "MSHS"
            Case "MESH"
                readglwmesh()
            Case "ENTS"
            Case "ENTI"
                gcurgent = readglwentity()
            Case "EFRM"
                gcurgent\base_frame = readglwframe()
                gentitysettime(gcurgent, 0.0)
            Case "EANM"
                gcurgent\anim_length = glwreadfloat()
                gcurgent\anim_speed = 1.0
            Case "EKFR"
                keyframe = readglwframe()
                tail_frame = gcurgent\keyframes
                If tail_frame = Null
                    gcurgent\keyframes = keyframe
                Else
                    While tail_frame\next_frame <> Null
                        tail_frame = tail_frame\next_frame
                    Wend
                    tail_frame\next_frame = keyframe
                EndIf
            Case "EFDS"
            Case "EFLD"
                fld = New gentfield
                fld\name = glwreadstring()
                fld\value = glwreadstring()
                tail_field = gcurgent\fields
                If tail_field = Null
                    gcurgent\fields = fld
                Else
                    While tail_field\next_field <> Null
                        tail_field = tail_field\next_field
                    Wend
                    tail_field\next_field = fld
                EndIf
        End Select
        readglwchunks(minor_ver)
        glwexitchunk()
    Wend
    Return
End Function

; === _freadglwmesh @ 0x00d300 (2384 B) ===
Function readglwmesh()
    Local mesh_name$
    Local filename$
    Local mesh_type
    Local tex_count
    Local entity
    Local mesh_type_sel
    Local light_type_sel$
    Local mesh.gmesh*
    Local layer_idx
    Local tex_file$
    Local tex_flags
    Local tex_blend
    Local scale_u#
    Local scale_v#
    Local tex_handle
    Local tail_mesh.gmesh*
    mesh_name = glwreadstring()
    filename = glwreadstring()
    mesh_type = glwreadbyte()
    tex_count = glwreadbyte()
    ClearTextureFilters()
    entity = 0
    mesh_type_sel = mesh_type
    Select mesh_type_sel
        Case 0
            TextureFilter("", 9)
            If Instr(Upper(filename), ".GLM", 1) <> 0
                entity = loadglm(filename, "", 4)
            Else
                entity = LoadMesh(filename, 0)
            EndIf
        Case 1
            entity = LoadTerrain(filename, 0)
        Case 3
            entity = CreatePlane(2, 0)
        Case 2
            entity = LoadSprite(filename, 9, 0)
        Case 4
            light_type_sel = filename
            Select light_type_sel
                Case "1"
                    entity = CreateLight(1, 0)
                Case "2"
                    entity = CreateLight(2, 0)
                Case "3"
                    entity = CreateLight(3, 0)
            End Select
        Case 5
            entity = CreatePivot(0)
        Case 6
            entity = CreatePivot(0)
        Case 7
            entity = CreatePivot(0)
    End Select
    HideEntity(entity)
    mesh = New gmesh
    mesh\name = mesh_name
    mesh\entity = entity
    mesh\mesh_type = mesh_type
    For layer_idx = 0 To tex_count - 1
        tex_file = glwreadstring()
        tex_flags = glwreadint()
        tex_blend = glwreadint()
        scale_u = glwreadfloat()
        scale_v = glwreadfloat()
        If ((mesh_type <> 4) And (mesh_type <> 5)) <> 0
            tex_handle = LoadTexture(tex_file, tex_flags)
            If tex_handle <> 0
                TextureBlend(tex_handle, tex_blend)
                ScaleTexture(tex_handle, scale_u, scale_v)
                EntityTexture(mesh\entity, tex_handle, 0, layer_idx)
                If ((layer_idx = 1) And (mesh_type = 1)) <> 0
                    mesh\detail_texture = tex_handle
                Else
                    FreeTexture(tex_handle)
                EndIf
            EndIf
        EndIf
    Next
    TextureFilter("", 9)
    tail_mesh = g_otempmeshes
    If tail_mesh = Null
        g_otempmeshes = mesh
    Else
        While tail_mesh\next_mesh <> Null
            tail_mesh = tail_mesh\next_mesh
        Wend
        tail_mesh\next_mesh = mesh
    EndIf
    Return
End Function

; === _freadglwentity @ 0x00dc50 (6688 B) ===
Function readglwentity.gentity*()
    Local gent.gentity*
    Local ent_name$
    Local mesh_name$
    Local mesh.gmesh*
    Local param_count
    Local param_idx
    Local mesh_type_sel
    Local mirror_ent
    Local cross_sprite
    Local bounds_cube
    Local cube_xz#
    Local cube_y#
    Local proxy_mesh
    Local sprite_ent
    Local cross_face
    Local tail_ent.gentity*
    gent = New gentity
    ent_name = glwreadstring()
    mesh_name = glwreadstring()
    gent\name = ent_name
    mesh = findgmesh(mesh_name)
    gent\mesh_type = mesh\mesh_type
    gent\user_data = New gentusr
    If ((mesh\mesh_type <> 0) And (mesh\mesh_type <> 2)) <> 0
        gent\entity = mesh\entity
    Else
        gent\entity = CopyEntity(mesh\entity, 0)
    EndIf
    gent\shininess = glwreadfloat()
    gent\alpha = glwreadfloat()
    gent\color_r = glwreadfloat()
    gent\color_g = glwreadfloat()
    gent\color_b = glwreadfloat()
    gent\blend = glwreadbyte()
    gent\fx = glwreadint()
    gent\visible = glwreadbyte()
    param_count = glwreadbyte()
    For param_idx = 0 To param_count - 1
        gent\params(param_idx) = glwreadstring()
    Next
    mesh_type_sel = mesh\mesh_type
    Select mesh_type_sel
        Case 1
            TerrainDetail(gent\entity, Int(gent\params(0)), Int(gent\params(1)))
            TerrainShading(gent\entity, Int(gent\params(2)))
        Case 3
            If gent\params(0) = "1"
                mirror_ent = CreateMirror(gent\entity)
                PositionEntity(mirror_ent, 0.0, 0.0, 0.0, 0)
                NameEntity(mirror_ent, "mirror")
            EndIf
        Case 2
            RotateSprite(gent\entity, Float(gent\params(0)))
            If Len(gent\params(1)) > 2
                parsestring(gent\params(1), " ")
                t_26 = Float(getparsedstring(0))
                ScaleSprite(gent\entity, t_26, Float(getparsedstring(1)))
            EndIf
            If gent\params(2) < "5"
                SpriteViewMode(gent\entity, Int(gent\params(2)))
            Else
                gent\fx = gent\fx Or 16
                SpriteViewMode(gent\entity, 2)
                cross_sprite = CopyEntity(gent\entity, 0)
                NameEntity(cross_sprite, "_child")
                EntityParent(cross_sprite, gent\entity, 1)
                PositionEntity(cross_sprite, 0.0, 0.0, 0.0, 0)
                RotateEntity(cross_sprite, 0.0, 90.0, 0.0, 0)
                EntityShininess(cross_sprite, gent\shininess)
                EntityAlpha(cross_sprite, gent\alpha)
                EntityColor(cross_sprite, gent\color_r, gent\color_g, gent\color_b)
                EntityBlend(cross_sprite, gent\blend)
                EntityFX(cross_sprite, gent\fx)
                bounds_cube = CreateCube(gent\entity)
                cube_xz = Float(getparsedstring(0)) / 4.0
                cube_y = Float(getparsedstring(0))
                ScaleEntity(bounds_cube, cube_xz, cube_y, cube_xz, 0)
                PositionEntity(bounds_cube, 0.0, -0.69999999, 0.0, 0)
                EntityAlpha(bounds_cube, 0.0)
            EndIf
            If Len(gent\params(3)) > 2
                parsestring(gent\params(3), " ")
                t_40 = Float(getparsedstring(0))
                HandleSprite(gent\entity, t_40, Float(getparsedstring(1)))
            EndIf
        Case 4
            LightRange(gent\entity, Float(gent\params(0)))
            If Len(gent\params(1)) > 2
                parsestring(gent\params(1), " ")
                t_47 = Float(getparsedstring(0))
                LightConeAngles(gent\entity, t_47, Float(getparsedstring(1)))
            EndIf
    End Select
    If ((((mesh\mesh_type <> 4) And (mesh\mesh_type <> 5)) And (mesh\mesh_type <> 6)) And (mesh\mesh_type <> 7)) <> 0
        EntityShininess(gent\entity, gent\shininess)
        EntityAlpha(gent\entity, gent\alpha)
        EntityColor(gent\entity, gent\color_r, gent\color_g, gent\color_b)
        EntityBlend(gent\entity, gent\blend)
        EntityFX(gent\entity, gent\fx)
    ElseIf mesh\mesh_type = 4
        LightColor(gent\entity, gent\color_r, gent\color_g, gent\color_b)
    EndIf
    If mesh\mesh_type = 2
        If (((gent\params(2) = "1") Or (gent\params(2) = "3")) Or (gent\params(2) = "4")) <> 0
            proxy_mesh = CreateSphere(2, gent\entity)
            parsestring(gent\params(1), " ")
            t_56 = Float(getparsedstring(1))
            t_58 = Float(getparsedstring(0))
            ScaleMesh(proxy_mesh, Float(getparsedstring(0)), t_56, t_58)
            EntityAlpha(proxy_mesh, 0.0)
            EntityParent(proxy_mesh, 0, 1)
            sprite_ent = gent\entity
            gent\entity = proxy_mesh
            EntityParent(sprite_ent, gent\entity, 1)
        ElseIf gent\params(2) = "2"
            proxy_mesh = glwcreateface(gent\entity, 1)
            parsestring(gent\params(1), " ")
            t_65 = Float(getparsedstring(1))
            ScaleMesh(proxy_mesh, Float(getparsedstring(0)), t_65, 1.0)
            EntityAlpha(proxy_mesh, 0.0)
            EntityParent(proxy_mesh, 0, 1)
            sprite_ent = gent\entity
            gent\entity = proxy_mesh
            EntityParent(sprite_ent, gent\entity, 1)
        Else
            proxy_mesh = glwcreateface(gent\entity, 1)
            parsestring(gent\params(1), " ")
            t_71 = Float(getparsedstring(1))
            ScaleMesh(proxy_mesh, Float(getparsedstring(0)), t_71, 1.0)
            EntityAlpha(proxy_mesh, 0.0)
            EntityParent(proxy_mesh, 0, 1)
            sprite_ent = gent\entity
            gent\entity = proxy_mesh
            EntityParent(sprite_ent, gent\entity, 1)
            cross_face = glwcreateface(proxy_mesh, 1)
            t_76 = Float(getparsedstring(1))
            ScaleMesh(cross_face, Float(getparsedstring(0)), t_76, 1.0)
            RotateEntity(cross_face, 0.0, 90.0, 0.0, 0)
            EntityAlpha(cross_face, 0.0)
        EndIf
    EndIf
    gent\detail_texture = mesh\detail_texture
    If gent\visible <> 0
        ShowEntity(gent\entity)
    Else
        HideEntity(gent\entity)
    EndIf
    gent\world = gcurglworld
    tail_ent = gcurglworld\entities
    If tail_ent = Null
        gcurglworld\entities = gent
    Else
        While tail_ent\next_entity <> Null
            tail_ent = tail_ent\next_entity
        Wend
        tail_ent\next_entity = gent
    EndIf
    Return gent
End Function

; === _fglwcreateface @ 0x00f670 (528 B) ===
Function glwcreateface(parent, double_sided)
    Local mesh
    Local surface
    mesh = CreateMesh(parent)
    surface = CreateSurface(mesh, 0)
    AddVertex(surface, -1.0, 1.0, 0.0, 0.0, 0.0, 1.0)
    AddVertex(surface, 1.0, 1.0, 0.0, 1.0, 0.0, 1.0)
    AddVertex(surface, 1.0, -1.0, 0.0, 1.0, 1.0, 1.0)
    AddVertex(surface, -1.0, -1.0, 0.0, 0.0, 1.0, 1.0)
    AddTriangle(surface, 0, 1, 2)
    AddTriangle(surface, 0, 2, 3)
    If double_sided <> 0
        AddTriangle(surface, 2, 1, 0)
        AddTriangle(surface, 3, 2, 0)
    EndIf
    Return mesh
End Function

; === _freadglwframe @ 0x00f880 (1840 B) ===
Function readglwframe.gentframe*()
    Local frame.gentframe*
    Local debug_str$
    frame = New gentframe
    frame\frame_time = glwreadfloat()
    frame\pos_x = glwreadfloat()
    frame\pos_y = glwreadfloat()
    frame\pos_z = glwreadfloat()
    frame\pitch = glwreadfloat()
    frame\yaw = glwreadfloat()
    frame\roll = glwreadfloat()
    frame\scale_x = glwreadfloat()
    frame\scale_y = glwreadfloat()
    frame\scale_z = glwreadfloat()
    debug_str = (Str(frame\frame_time) + "(")
    debug_str = ((((((debug_str + "Pos=") + Str(frame\pos_x)) + ",") + Str(frame\pos_y)) + ",") + Str(frame\pos_z)) + "  "
    debug_str = ((((((debug_str + "Angles=") + Str(frame\pitch)) + ",") + Str(frame\yaw)) + ",") + Str(frame\roll)) + "  "
    debug_str = (((((((debug_str + "Scale=") + Str(frame\scale_x)) + ",") + Str(frame\scale_y)) + ",") + Str(frame\scale_z)) + ")")
    Return frame
End Function

; === _fapplygenv @ 0x00ffb0 (1856 B) ===
Function applygenv()
    AmbientLight(gcurglworld\env\ambient_r, gcurglworld\env\ambient_g, gcurglworld\env\ambient_b)
    If gcurglworld\env\skybox_entity <> 0
        FreeEntity(gcurglworld\env\skybox_entity)
        gcurglworld\env\skybox_entity = 0
    EndIf
    If gcurglworld\env\skybox_enabled <> 0
        If FileType(((gcurglworld\env\skybox_path + "_FR") + ".bmp")) <> 0
            gcurglworld\env\skybox_entity = loadskybox(gcurglworld\env\skybox_path, ".bmp", gcurglworld\env\skybox_scale, gcurglworld\env\skybox_offset_y)
        ElseIf FileType(((gcurglworld\env\skybox_path + "_FR") + ".png")) <> 0
            gcurglworld\env\skybox_entity = loadskybox(gcurglworld\env\skybox_path, ".png", gcurglworld\env\skybox_scale, gcurglworld\env\skybox_offset_y)
        ElseIf FileType(((gcurglworld\env\skybox_path + "_FR") + ".jpg")) <> 0
            gcurglworld\env\skybox_entity = loadskybox(gcurglworld\env\skybox_path, ".jpg", gcurglworld\env\skybox_scale, gcurglworld\env\skybox_offset_y)
        EndIf
    EndIf
    CameraFogMode(gcurglworld\camera, gcurglworld\env\fog_mode)
    CameraFogColor(gcurglworld\camera, gcurglworld\env\fog_r, gcurglworld\env\fog_g, gcurglworld\env\fog_b)
    CameraFogRange(gcurglworld\camera, gcurglworld\env\fog_near, gcurglworld\env\fog_far)
    CameraClsColor(gcurglworld\camera, gcurglworld\env\cls_r, gcurglworld\env\cls_g, gcurglworld\env\cls_b)
    CameraRange(gcurglworld\camera, gcurglworld\env\cam_near, gcurglworld\env\cam_far)
    Return 0
End Function

; === _ffindgmesh @ 0x0106f0 (336 B) ===
Function findgmesh.gmesh*(mesh_name$)
    Local cur_mesh.gmesh*
    cur_mesh = g_otempmeshes
    While cur_mesh <> Null
        If cur_mesh\name = mesh_name
            Return cur_mesh
        EndIf
        cur_mesh = cur_mesh\next_mesh
    Wend
    Return Null
End Function

; === _ffindgentity @ 0x010840 (352 B) ===
Function findgentity.gentity*(world.glworld*, ent_name$)
    Local cur_ent.gentity*
    cur_ent = world\entities
    While cur_ent <> Null
        If cur_ent\name = ent_name
            Return cur_ent
        EndIf
        cur_ent = cur_ent\next_entity
    Wend
    Return Null
End Function

; === _ffindgentitybyent @ 0x0109a0 (240 B) ===
Function findgentitybyent.gentity*(world.glworld*, entity)
    Local cur_ent.gentity*
    cur_ent = world\entities
    While cur_ent <> Null
        If cur_ent\entity = entity
            Return cur_ent
        EndIf
        cur_ent = cur_ent\next_entity
    Wend
    Return Null
End Function

; === _fgentitysettime @ 0x010a90 (2672 B) ===
Function gentitysettime(gent.gentity*, anim_time#)
    Local prev_frame.gentframe*
    Local next_frame.gentframe*
    Local orig_parent
    Local temp_pivot
    Local base_frame.gentframe*
    Local frame_span#
    Local elapsed_time#
    Local interp_t#
    Local pos_x#
    Local pos_y#
    Local pos_z#
    Local pitch#
    Local yaw#
    Local roll#
    Local scale_x#
    Local scale_y#
    Local scale_z#
    If anim_time > gent\anim_length
        anim_time = gent\anim_length
    EndIf
    If anim_time < 0.0
        anim_time = 0.0
    EndIf
    If gent\keyframes = Null
        prev_frame = gent\base_frame
        PositionEntity(gent\entity, prev_frame\pos_x, prev_frame\pos_y, prev_frame\pos_z, 0)
        RotateEntity(gent\entity, prev_frame\pitch, prev_frame\yaw, prev_frame\roll, 0)
        If ((gent\mesh_type <> 6) And (gent\mesh_type <> 7)) <> 0
            ScaleEntity(gent\entity, prev_frame\scale_x, prev_frame\scale_y, prev_frame\scale_z, 0)
        EndIf
        Return 0
    EndIf
    next_frame = gent\keyframes
    prev_frame = Null
    While next_frame <> Null
        If next_frame\frame_time > anim_time
            Exit
        EndIf
        If next_frame\frame_time = anim_time
            prev_frame = next_frame
            next_frame = Null
            Exit
        EndIf
        prev_frame = next_frame
        next_frame = next_frame\next_frame
    Wend
    orig_parent = GetParent(gent\entity)
    temp_pivot = CreatePivot(orig_parent)
    base_frame = gent\base_frame
    PositionEntity(temp_pivot, base_frame\pos_x, base_frame\pos_y, base_frame\pos_z, 0)
    RotateEntity(temp_pivot, base_frame\pitch, base_frame\yaw, base_frame\roll, 0)
    EntityParent(gent\entity, temp_pivot, 1)
    If next_frame <> Null
        frame_span = next_frame\frame_time - prev_frame\frame_time
        elapsed_time = anim_time - prev_frame\frame_time
        interp_t = elapsed_time / frame_span
        If frame_span = 0.0
            interp_t = 0.0
        EndIf
        pos_x = ((1.0 - interp_t) * prev_frame\pos_x) + (interp_t * next_frame\pos_x)
        pos_y = ((1.0 - interp_t) * prev_frame\pos_y) + (interp_t * next_frame\pos_y)
        pos_z = ((1.0 - interp_t) * prev_frame\pos_z) + (interp_t * next_frame\pos_z)
        pitch = curveangle(prev_frame\pitch, next_frame\pitch, interp_t)
        yaw = curveangle(prev_frame\yaw, next_frame\yaw, interp_t)
        roll = curveangle(prev_frame\roll, next_frame\roll, interp_t)
        scale_x = ((1.0 - interp_t) * prev_frame\scale_x) + (interp_t * next_frame\scale_x)
        scale_y = ((1.0 - interp_t) * prev_frame\scale_y) + (interp_t * next_frame\scale_y)
        scale_z = ((1.0 - interp_t) * prev_frame\scale_z) + (interp_t * next_frame\scale_z)
        PositionEntity(gent\entity, pos_x, pos_y, pos_z, 0)
        RotateEntity(gent\entity, pitch, yaw, roll, 0)
        If ((gent\mesh_type <> 6) And (gent\mesh_type <> 7)) <> 0
        EndIf
    Else
        PositionEntity(gent\entity, prev_frame\pos_x, prev_frame\pos_y, prev_frame\pos_z, 0)
        RotateEntity(gent\entity, prev_frame\pitch, prev_frame\yaw, prev_frame\roll, 0)
        If ((gent\mesh_type <> 6) And (gent\mesh_type <> 7)) <> 0
        EndIf
    EndIf
    EntityParent(gent\entity, orig_parent, 1)
    FreeEntity(temp_pivot)
    gent\anim_time = anim_time
    Return 0
End Function

; === _fgentitysetparent @ 0x011500 (576 B) ===
Function gentitysetparent(gent.gentity*, parent)
    EntityParent(gent\entity, parent, 1)
    NameEntity(gent\entity, "_child")
    gent\parent = parent
    gent\base_frame\pos_x = EntityX(gent\entity, 0)
    gent\base_frame\pos_y = EntityY(gent\entity, 0)
    gent\base_frame\pos_z = EntityZ(gent\entity, 0)
    gent\base_frame\pitch = EntityPitch(gent\entity, 0)
    gent\base_frame\yaw = EntityYaw(gent\entity, 0)
    gent\base_frame\roll = EntityRoll(gent\entity, 0)
    Return 0
End Function

; === _fglworldgetgentities @ 0x011740 (48 B) ===
Function glworldgetgentities.gentity*(world.glworld*)
    Return world\entities
End Function

; === _fglworldnextgentity @ 0x011770 (48 B) ===
Function glworldnextgentity.gentity*(gent.gentity*)
    Return gent\next_entity
End Function

; === _fgentitygetfields @ 0x0117a0 (48 B) ===
Function gentitygetfields.gentfield*(gent.gentity*)
    Return gent\fields
End Function

; === _fgentitynextfield @ 0x0117d0 (48 B) ===
Function gentitynextfield.gentfield*(fld.gentfield*)
    Return fld\next_field
End Function

; === _fgentitygetfield @ 0x011800 (352 B) ===
Function gentitygetfield.gentfield*(gent.gentity*, field_name$)
    Local cur_field.gentfield*
    cur_field = gent\fields
    While cur_field <> Null
        If cur_field\name = field_name
            Return cur_field
        EndIf
        cur_field = cur_field\next_field
    Wend
    Return Null
End Function

; === _fgentitygetfieldvalue @ 0x011960 (416 B) ===
Function gentitygetfieldvalue$(gent.gentity*, field_name$)
    Local cur_field.gentfield*
    cur_field = gent\fields
    While cur_field <> Null
        If cur_field\name = field_name
            Return cur_field\value
        EndIf
        cur_field = cur_field\next_field
    Wend
    Return ""
End Function

; === _fglworldupdate @ 0x011b00 (480 B) ===
Function glworldupdate(world.glworld*, update_entities)
    Local cur_ent.gentity*
    If world\env\skybox_entity <> 0
        PositionEntity(world\env\skybox_entity, EntityX(world\camera, 0), EntityY(world\camera, 0), EntityZ(world\camera, 0), 0)
    EndIf
    If update_entities <> 0
        cur_ent = world\entities
        While cur_ent <> Null
            updategentity(cur_ent)
            cur_ent = cur_ent\next_entity
        Wend
    EndIf
    Return 0
End Function

; === _fupdategentity @ 0x011ce0 (768 B) ===
Function updategentity(gent.gentity*)
    If gent\anim_playing <> 0
        If gent\anim_forward <> 0
            gent\anim_time = (g_fdeltatime * gent\anim_speed) + gent\anim_time
        Else
            gent\anim_time = gent\anim_time - (g_fdeltatime * gent\anim_speed)
        EndIf
        If gent\anim_time > gent\anim_length
            If gent\anim_mode = 1
                gent\anim_time = 0.0
            ElseIf gent\anim_mode = 2
                gent\anim_forward = gent\anim_forward = 0
                gent\anim_time = gent\anim_length
            ElseIf gent\anim_mode = 3
                gent\anim_time = gent\anim_length
                gent\anim_playing = 0
            EndIf
        EndIf
        If gent\anim_time < 0.0
            If gent\anim_mode = 1
                gent\anim_time = gent\anim_length
            ElseIf gent\anim_mode = 2
                gent\anim_forward = gent\anim_forward = 0
                gent\anim_time = gent\anim_length
            ElseIf gent\anim_mode = 3
                gent\anim_time = 0.0
                gent\anim_playing = 0
            EndIf
        EndIf
        gentitysettime(gent, gent\anim_time)
    EndIf
    Return 0
End Function

; === _fanimategentity @ 0x011fe0 (176 B) ===
Function animategentity(gent.gentity*, anim_mode, start_time#)
    gent\anim_time = start_time
    If anim_mode = 0
        gent\anim_playing = 0
    Else
        gent\anim_playing = 1
        gentitysettime(gent, gent\anim_time)
    EndIf
    gent\anim_mode = anim_mode
    gent\anim_forward = 1
    Return 0
End Function

; === _fgentityspheretest @ 0x012090 (1488 B) ===
Function gentityspheretest(gent.gentity*, x#, y#, z#, radius#)
    Local max_x#
    Local max_y#
    Local max_z#
    Local min_x#
    Local min_y#
    Local min_z#
    Local dist_sq#
    Local dx#
    Local dy#
    Local dz#
    Local surface_dist#
    If gent\mesh_type = 6
        TFormPoint(x, y, z, 0, gent\entity)
        x = TFormedX()
        y = TFormedY()
        z = TFormedZ()
        max_x = gent\base_frame\scale_x
        max_y = gent\base_frame\scale_y
        max_z = gent\base_frame\scale_z
        min_x = -max_x
        min_y = -max_y
        min_z = -max_z
        dist_sq = 0.0
        If x < min_x
            dist_sq = ((x - min_x) ^ 2.0) + dist_sq
        ElseIf x > max_x
            dist_sq = ((x - max_x) ^ 2.0) + dist_sq
        EndIf
        If y < min_y
            dist_sq = ((y - min_y) ^ 2.0) + dist_sq
        ElseIf y > max_y
            dist_sq = ((y - max_y) ^ 2.0) + dist_sq
        EndIf
        If z < min_z
            dist_sq = ((z - min_z) ^ 2.0) + dist_sq
        ElseIf z > max_z
            dist_sq = ((z - max_z) ^ 2.0) + dist_sq
        EndIf
        If (radius ^ 2.0) > dist_sq
            Return 1
        EndIf
    ElseIf gent\mesh_type = 7
        dx = EntityX(gent\entity, 1) - x
        dy = EntityY(gent\entity, 1) - y
        dz = EntityZ(gent\entity, 1) - z
        surface_dist = Sqr((((dx ^ 2.0) + (dy ^ 2.0)) + (dz ^ 2.0))) - gent\base_frame\scale_x
        If surface_dist < radius
            Return 1
        EndIf
    EndIf
    Return 0
End Function

; === _fgetbspheregentity @ 0x012660 (288 B) ===
Function getbspheregentity.gentity*(world.glworld*, x#, y#, z#, radius#)
    Local cur_ent.gentity*
    cur_ent = world\entities
    While cur_ent <> Null
        If gentityspheretest(cur_ent, x, y, z, radius) <> 0
            Return cur_ent
        EndIf
        cur_ent = cur_ent\next_entity
    Wend
    Return Null
End Function
