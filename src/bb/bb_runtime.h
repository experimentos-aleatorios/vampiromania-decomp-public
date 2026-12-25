#ifndef VOG_BB_RUNTIME_H
#define VOG_BB_RUNTIME_H

#include "bb_core.h"

/* All 262 Blitz3D built-in runtime APIs extracted verbatim from vog.exe .rdata. */
int32_t _faddtriangle(int32_t surface, int32_t v0, int32_t v1, int32_t v2); /* %AddTriangle%surface%v0%v1%v2 */
int32_t _faddvertex(int32_t surface, float x, float y, float z, float u, float v, float w); /* %AddVertex%surface#x#y#z#u=0#v=0#w=1 */
void _faligntovector(int32_t entity, float vector_x, float vector_y, float vector_z, int32_t axis, float rate); /* AlignToVector%entity#vector_x#vector_y#vector_z%axis#rate=1 */
void _fambientlight(float red, float green, float blue); /* AmbientLight#red#green#blue */
void _fanimate(int32_t entity, int32_t mode, float speed, int32_t sequence, float transition); /* Animate%entity%mode=1#speed=1%sequence=0#transition=0 */
int32_t _fanimating(int32_t entity); /* %Animating%entity */
int32_t _fanimseq(int32_t entity); /* %AnimSeq%entity */
float _fanimtime(int32_t entity); /* #AnimTime%entity */
void _fapptitle(BBStr * title, BBStr * close_prompt); /* AppTitle$title$close_prompt="" */
int32_t _fasc(BBStr * string); /* %Asc$string */
float _fatan2(float floata, float floatb); /* #ATan2#floata#floatb */
int32_t _favailvidmem(void); /* %AvailVidMem */
int32_t _fbackbuffer(void); /* %BackBuffer */
int32_t _fbanksize(int32_t bank); /* %BankSize%bank */
void _fbrushalpha(int32_t brush, float alpha); /* BrushAlpha%brush#alpha */
void _fbrushshininess(int32_t brush, float shininess); /* BrushShininess%brush#shininess */
void _fbrushtexture(int32_t brush, int32_t texture, int32_t frame, int32_t index); /* BrushTexture%brush%texture%frame=0%index=0 */
int32_t _fcalldll(BBStr * dll_name, BBStr * func_name, int32_t in_bank, int32_t out_bank); /* %CallDLL$dll_name$func_name%in_bank=0%out_bank=0 */
void _fcameraclscolor(int32_t camera, float red, float green, float blue); /* CameraClsColor%camera#red#green#blue */
void _fcamerafogcolor(int32_t camera, float red, float green, float blue); /* CameraFogColor%camera#red#green#blue */
void _fcamerafogmode(int32_t camera, int32_t mode); /* CameraFogMode%camera%mode */
void _fcamerafogrange(int32_t camera, float near, float far); /* CameraFogRange%camera#near#far */
int32_t _fcamerapick(int32_t camera, float viewport_x, float viewport_y); /* %CameraPick%camera#viewport_x#viewport_y */
void _fcamerarange(int32_t camera, float near, float far); /* CameraRange%camera#near#far */
void _fcaptureworld(void); /* CaptureWorld */
void _fchangedir(BBStr * dir); /* ChangeDir$dir */
void _fchannelpan(int32_t channel, float pan); /* ChannelPan%channel#pan */
void _fchannelpitch(int32_t channel, int32_t pitch); /* ChannelPitch%channel%pitch */
int32_t _fchannelplaying(int32_t channel); /* %ChannelPlaying%channel */
void _fchannelvolume(int32_t channel, float volume); /* ChannelVolume%channel#volume */
BBStr * _fchr(int32_t ascii); /* $Chr%ascii */
void _fclearcollisions(void); /* ClearCollisions */
void _fcleartexturefilters(void); /* ClearTextureFilters */
void _fclosefile(int32_t file_stream); /* CloseFile%file_stream */
void _fclosemovie(int32_t movie); /* CloseMovie%movie */
void _fcls(void); /* Cls */
void _fclscolor(int32_t red, int32_t green, int32_t blue); /* ClsColor%red%green%blue */
int32_t _fcollisionentity(int32_t entity, int32_t collision_index); /* %CollisionEntity%entity%collision_index */
float _fcollisionnx(int32_t entity, int32_t collision_index); /* #CollisionNX%entity%collision_index */
float _fcollisionny(int32_t entity, int32_t collision_index); /* #CollisionNY%entity%collision_index */
float _fcollisionnz(int32_t entity, int32_t collision_index); /* #CollisionNZ%entity%collision_index */
void _fcollisions(int32_t source_type, int32_t destination_type, int32_t method, int32_t response); /* Collisions%source_type%destination_type%method%response */
void _fcolor(int32_t red, int32_t green, int32_t blue); /* Color%red%green%blue */
int32_t _fcopyentity(int32_t entity, int32_t parent); /* %CopyEntity%entity%parent=0 */
int32_t _fcountchildren(int32_t entity); /* %CountChildren%entity */
int32_t _fcountcollisions(int32_t entity); /* %CountCollisions%entity */
int32_t _fcountgfxdrivers(void); /* %CountGfxDrivers */
int32_t _fcountgfxmodes(void); /* %CountGfxModes */
int32_t _fcountvertices(int32_t surface); /* %CountVertices%surface */
int32_t _fcreatebank(int32_t size); /* %CreateBank%size=0 */
int32_t _fcreatebrush(float red, float green, float blue); /* %CreateBrush#red=255#green=255#blue=255 */
int32_t _fcreatecamera(int32_t parent); /* %CreateCamera%parent=0 */
int32_t _fcreatecube(int32_t parent); /* %CreateCube%parent=0 */
int32_t _fcreatecylinder(int32_t segments, int32_t solid, int32_t parent); /* %CreateCylinder%segments=8%solid=1%parent=0 */
void _fcreatedir(BBStr * dir); /* CreateDir$dir */
int32_t _fcreateimage(int32_t width, int32_t height, int32_t frames); /* %CreateImage%width%height%frames=1 */
int32_t _fcreatelight(int32_t type, int32_t parent); /* %CreateLight%type=1%parent=0 */
int32_t _fcreatelistener(int32_t parent, float rolloff_factor, float doppler_scale, float distance_scale); /* %CreateListener%parent#rolloff_factor=1#doppler_scale=1#distance_scale=1 */
int32_t _fcreatemesh(int32_t parent); /* %CreateMesh%parent=0 */
int32_t _fcreatemirror(int32_t parent); /* %CreateMirror%parent=0 */
int32_t _fcreatepivot(int32_t parent); /* %CreatePivot%parent=0 */
int32_t _fcreateplane(int32_t segments, int32_t parent); /* %CreatePlane%segments=1%parent=0 */
int32_t _fcreatesphere(int32_t segments, int32_t parent); /* %CreateSphere%segments=8%parent=0 */
int32_t _fcreatesprite(int32_t parent); /* %CreateSprite%parent=0 */
int32_t _fcreatesurface(int32_t mesh, int32_t brush); /* %CreateSurface%mesh%brush=0 */
BBStr * _fcurrentdate(void); /* $CurrentDate */
BBStr * _fcurrentdir(void); /* $CurrentDir */
BBStr * _fcurrenttime(void); /* $CurrentTime */
void _fdebuglog(BBStr * text); /* DebugLog$text */
void _fdeletefile(BBStr * file); /* DeleteFile$file */
void _fdrawblock(int32_t image, int32_t x, int32_t y, int32_t frame); /* DrawBlock%image%x%y%frame=0 */
void _fdrawimage(int32_t image, int32_t x, int32_t y, int32_t frame); /* DrawImage%image%x%y%frame=0 */
int32_t _fdrawmovie(int32_t movie, int32_t x, int32_t y, int32_t w, int32_t h); /* %DrawMovie%movie%x=0%y=0%w=-1%h=-1 */
int32_t _femitsound(int32_t sound, int32_t entity); /* %EmitSound%sound%entity */
void _fend(void); /* End */
void _fentityalpha(int32_t entity, float alpha); /* EntityAlpha%entity#alpha */
void _fentityautofade(int32_t entity, float near, float far); /* EntityAutoFade%entity#near#far */
void _fentityblend(int32_t entity, int32_t blend); /* EntityBlend%entity%blend */
void _fentitybox(int32_t entity, float x, float y, float z, float width, float height, float depth); /* EntityBox%entity#x#y#z#width#height#depth */
void _fentitycolor(int32_t entity, float red, float green, float blue); /* EntityColor%entity#red#green#blue */
float _fentitydistance(int32_t source_entity, int32_t destination_entity); /* #EntityDistance%source_entity%destination_entity */
void _fentityfx(int32_t entity, int32_t fx); /* EntityFX%entity%fx */
BBStr * _fentityname(int32_t entity); /* $EntityName%entity */
void _fentityorder(int32_t entity, int32_t order); /* EntityOrder%entity%order */
void _fentityparent(int32_t entity, int32_t parent, int32_t global); /* EntityParent%entity%parent%global=1 */
void _fentitypickmode(int32_t entity, int32_t pick_geometry, int32_t obscurer); /* EntityPickMode%entity%pick_geometry%obscurer=1 */
float _fentitypitch(int32_t entity, int32_t global); /* #EntityPitch%entity%global=0 */
void _fentityradius(int32_t entity, float radius); /* EntityRadius%entity#radius */
float _fentityroll(int32_t entity, int32_t global); /* #EntityRoll%entity%global=0 */
void _fentityshininess(int32_t entity, float shininess); /* EntityShininess%entity#shininess */
void _fentitytexture(int32_t entity, int32_t texture, int32_t frame, int32_t index); /* EntityTexture%entity%texture%frame=0%index=0 */
void _fentitytype(int32_t entity, int32_t collision_type, int32_t recursive); /* EntityType%entity%collision_type%recursive=0 */
int32_t _fentityvisible(int32_t src_entity, int32_t dest_entity); /* %EntityVisible%src_entity%dest_entity */
float _fentityx(int32_t entity, int32_t global); /* #EntityX%entity%global=0 */
float _fentityy(int32_t entity, int32_t global); /* #EntityY%entity%global=0 */
float _fentityyaw(int32_t entity, int32_t global); /* #EntityYaw%entity%global=0 */
float _fentityz(int32_t entity, int32_t global); /* #EntityZ%entity%global=0 */
int32_t _feof(int32_t stream); /* %Eof%stream */
int32_t _fextractanimseq(int32_t entity, int32_t first_frame, int32_t last_frame, int32_t anim_seq); /* %ExtractAnimSeq%entity%first_frame%last_frame%anim_seq=0 */
int32_t _ffilepos(int32_t file_stream); /* %FilePos%file_stream */
int32_t _ffilesize(BBStr * file); /* %FileSize$file */
int32_t _ffiletype(BBStr * file); /* %FileType$file */
int32_t _ffindchild(int32_t entity, BBStr * name); /* %FindChild%entity$name */
void _ffitmesh(int32_t mesh, float x, float y, float z, float width, float height, float depth, int32_t uniform); /* FitMesh%mesh#x#y#z#width#height#depth%uniform=0 */
void _fflip(int32_t vwait); /* Flip%vwait=1 */
void _fflipmesh(int32_t mesh); /* FlipMesh%mesh */
float _ffloor(float float_val); /* #Floor#float */
void _fflushkeys(void); /* FlushKeys */
void _fflushmouse(void); /* FlushMouse */
int32_t _ffontheight(void); /* %FontHeight */
void _ffreebank(int32_t bank); /* FreeBank%bank */
void _ffreebrush(int32_t brush); /* FreeBrush%brush */
void _ffreeentity(int32_t entity); /* FreeEntity%entity */
void _ffreefont(int32_t font); /* FreeFont%font */
void _ffreeimage(int32_t image); /* FreeImage%image */
void _ffreesound(int32_t sound); /* FreeSound%sound */
void _ffreetexture(int32_t texture); /* FreeTexture%texture */
int32_t _ffrontbuffer(void); /* %FrontBuffer */
int32_t _fgetchild(int32_t entity, int32_t index); /* %GetChild%entity%index */
int32_t _fgetkey(void); /* %GetKey */
int32_t _fgetparent(int32_t entity); /* %GetParent%entity */
int32_t _fgetsurface(int32_t mesh, int32_t surface_index); /* %GetSurface%mesh%surface_index */
BBStr * _fgfxdrivername(int32_t driver); /* $GfxDriverName%driver */
int32_t _fgfxmodedepth(int32_t mode); /* %GfxModeDepth%mode */
int32_t _fgfxmodeexists(int32_t width, int32_t height, int32_t depth); /* %GfxModeExists%width%height%depth */
int32_t _fgfxmodeheight(int32_t mode); /* %GfxModeHeight%mode */
int32_t _fgfxmodewidth(int32_t mode); /* %GfxModeWidth%mode */
void _fgrabimage(int32_t image, int32_t x, int32_t y, int32_t frame); /* GrabImage%image%x%y%frame=0 */
void _fgraphics(int32_t width, int32_t height, int32_t depth, int32_t mode); /* Graphics%width%height%depth=0%mode=0 */
void _fgraphics3d(int32_t width, int32_t height, int32_t depth, int32_t mode); /* Graphics3D%width%height%depth=0%mode=0 */
int32_t _fgraphicsheight(void); /* %GraphicsHeight */
int32_t _fgraphicswidth(void); /* %GraphicsWidth */
void _fhandlesprite(int32_t sprite, float x_handle, float y_handle); /* HandleSprite%sprite#x_handle#y_handle */
BBStr * _fhex(int32_t value); /* $Hex%value */
void _fhideentity(int32_t entity); /* HideEntity%entity */
void _fhidepointer(void); /* HidePointer */
int32_t _fimageheight(int32_t image); /* %ImageHeight%image */
int32_t _fimagescollide(int32_t image1, int32_t x1, int32_t y1, int32_t frame1, int32_t image2, int32_t x2, int32_t y2, int32_t frame2); /* %ImagesCollide%image1%x1%y1%frame1%image2%x2%y2%frame2 */
int32_t _fimagewidth(int32_t image); /* %ImageWidth%image */
int32_t _finstr(BBStr * string, BBStr * find, int32_t from); /* %Instr$string$find%from=1 */
int32_t _fkeydown(int32_t key); /* %KeyDown%key */
int32_t _fkeyhit(int32_t key); /* %KeyHit%key */
BBStr * _fleft(BBStr * string, int32_t count); /* $Left$string%count */
int32_t _flen(BBStr * string); /* %Len$string */
void _flightcolor(int32_t light, float red, float green, float blue); /* LightColor%light#red#green#blue */
void _flightconeangles(int32_t light, float inner_angle, float outer_angle); /* LightConeAngles%light#inner_angle#outer_angle */
void _flightrange(int32_t light, float range); /* LightRange%light#range */
void _fline(int32_t x1, int32_t y1, int32_t x2, int32_t y2); /* Line%x1%y1%x2%y2 */
int32_t _flinepick(float x, float y, float z, float dx, float dy, float dz, float radius); /* %LinePick#x#y#z#dx#dy#dz#radius=0 */
int32_t _fload3dsound(BBStr * filename); /* %Load3DSound$filename */
int32_t _floadanimmesh(BBStr * file, int32_t parent); /* %LoadAnimMesh$file%parent=0 */
int32_t _floadanimtexture(BBStr * file, int32_t flags, int32_t width, int32_t height, int32_t first, int32_t count); /* %LoadAnimTexture$file%flags%width%height%first%count */
int32_t _floadbrush(BBStr * file, int32_t texture_flags, float u_scale, float v_scale); /* %LoadBrush$file%texture_flags=1#u_scale=1#v_scale=1 */
int32_t _floadbuffer(int32_t buffer, BBStr * bmpfile); /* %LoadBuffer%buffer$bmpfile */
void _floadermatrix(BBStr * file_ext, float xx, float xy, float xz, float yx, float yy, float yz, float zx, float zy, float zz); /* LoaderMatrix$file_ext#xx#xy#xz#yx#yy#yz#zx#zy#zz */
int32_t _floadfont(BBStr * fontname, int32_t height, int32_t bold, int32_t italic, int32_t underline); /* %LoadFont$fontname%height=12%bold=0%italic=0%underline=0 */
int32_t _floadimage(BBStr * bmpfile); /* %LoadImage$bmpfile */
int32_t _floadmesh(BBStr * file, int32_t parent); /* %LoadMesh$file%parent=0 */
int32_t _floadsound(BBStr * filename); /* %LoadSound$filename */
int32_t _floadsprite(BBStr * file, int32_t texture_flags, int32_t parent); /* %LoadSprite$file%texture_flags=1%parent=0 */
int32_t _floadterrain(BBStr * heightmap_file, int32_t parent); /* %LoadTerrain$heightmap_file%parent=0 */
int32_t _floadtexture(BBStr * file, int32_t flags); /* %LoadTexture$file%flags=1 */
void _floopsound(int32_t sound); /* LoopSound%sound */
BBStr * _flower(BBStr * string); /* $Lower$string */
void _fmaskimage(int32_t image, int32_t red, int32_t green, int32_t blue); /* MaskImage%image%red%green%blue */
BBStr * _fmid(BBStr * string, int32_t start, int32_t count); /* $Mid$string%start%count=-1 */
void _fmidhandle(int32_t image); /* MidHandle%image */
int32_t _fmillisecs(void); /* %MilliSecs */
int32_t _fmousehit(int32_t button); /* %MouseHit%button */
int32_t _fmousex(void); /* %MouseX */
int32_t _fmousey(void); /* %MouseY */
void _fmoveentity(int32_t entity, float x, float y, float z); /* MoveEntity%entity#x#y#z */
void _fmovemouse(int32_t x, int32_t y); /* MoveMouse%x%y */
int32_t _fmovieplaying(int32_t movie); /* %MoviePlaying%movie */
void _fnameentity(int32_t entity, BBStr * name); /* NameEntity%entity$name */
int32_t _fopenmovie(BBStr * file); /* %OpenMovie$file */
void _forigin(int32_t x, int32_t y); /* Origin%x%y */
void _fpausechannel(int32_t channel); /* PauseChannel%channel */
int32_t _fpeekbyte(int32_t bank, int32_t offset); /* %PeekByte%bank%offset */
int32_t _fpeekint(int32_t bank, int32_t offset); /* %PeekInt%bank%offset */
int32_t _fpickedentity(void); /* %PickedEntity */
float _fpickednx(void); /* #PickedNX */
float _fpickedny(void); /* #PickedNY */
float _fpickednz(void); /* #PickedNZ */
float _fpickedx(void); /* #PickedX */
float _fpickedy(void); /* #PickedY */
float _fpickedz(void); /* #PickedZ */
int32_t _fplaymusic(BBStr * midifile); /* %PlayMusic$midifile */
int32_t _fplaysound(int32_t sound); /* %PlaySound%sound */
void _fpokebyte(int32_t bank, int32_t offset, int32_t value); /* PokeByte%bank%offset%value */
void _fpokeint(int32_t bank, int32_t offset, int32_t value); /* PokeInt%bank%offset%value */
void _fpositionentity(int32_t entity, float x, float y, float z, int32_t global); /* PositionEntity%entity#x#y#z%global=0 */
void _fpositionmesh(int32_t mesh, float x, float y, float z); /* PositionMesh%mesh#x#y#z */
int32_t _frand(int32_t from, int32_t to); /* %Rand%from%to=1 */
int32_t _freadbyte(int32_t stream); /* %ReadByte%stream */
int32_t _freadfile(BBStr * filename); /* %ReadFile$filename */
float _freadfloat(int32_t stream); /* #ReadFloat%stream */
int32_t _freadint(int32_t stream); /* %ReadInt%stream */
BBStr * _freadline(int32_t stream); /* $ReadLine%stream */
BBStr * _freadstring(int32_t stream); /* $ReadString%stream */
void _frect(int32_t x, int32_t y, int32_t width, int32_t height, int32_t solid); /* Rect%x%y%width%height%solid=1 */
void _frenderworld(float tween); /* RenderWorld#tween=1 */
BBStr * _freplace(BBStr * string, BBStr * from, BBStr * to); /* $Replace$string$from$to */
void _fresetentity(int32_t entity); /* ResetEntity%entity */
BBStr * _fright(BBStr * string, int32_t count); /* $Right$string%count */
float _frnd(float from, float to); /* #Rnd#from#to=0 */
void _frotateentity(int32_t entity, float pitch, float yaw, float roll, int32_t global); /* RotateEntity%entity#pitch#yaw#roll%global=0 */
void _frotatemesh(int32_t mesh, float pitch, float yaw, float roll); /* RotateMesh%mesh#pitch#yaw#roll */
void _frotatesprite(int32_t sprite, float angle); /* RotateSprite%sprite#angle */
void _frotatetexture(int32_t texture, float angle); /* RotateTexture%texture#angle */
BBStr * _frset(BBStr * string, int32_t size); /* $RSet$string%size */
void _fruntimeerror(BBStr * message); /* RuntimeError$message */
int32_t _fsavebuffer(int32_t buffer, BBStr * bmpfile); /* %SaveBuffer%buffer$bmpfile */
void _fscaleentity(int32_t entity, float x_scale, float y_scale, float z_scale, int32_t global); /* ScaleEntity%entity#x_scale#y_scale#z_scale%global=0 */
void _fscaleimage(int32_t image, float xscale, float yscale); /* ScaleImage%image#xscale#yscale */
void _fscalemesh(int32_t mesh, float x_scale, float y_scale, float z_scale); /* ScaleMesh%mesh#x_scale#y_scale#z_scale */
void _fscalesprite(int32_t sprite, float x_scale, float y_scale); /* ScaleSprite%sprite#x_scale#y_scale */
void _fscaletexture(int32_t texture, float u_scale, float v_scale); /* ScaleTexture%texture#u_scale#v_scale */
void _fseedrnd(int32_t seed); /* SeedRnd%seed */
int32_t _fseekfile(int32_t file_stream, int32_t pos); /* %SeekFile%file_stream%pos */
void _fsetbuffer(int32_t buffer); /* SetBuffer%buffer */
void _fsetfont(int32_t font); /* SetFont%font */
void _fsetgfxdriver(int32_t driver); /* SetGfxDriver%driver */
void _fshowentity(int32_t entity); /* ShowEntity%entity */
void _fshowpointer(void); /* ShowPointer */
float _fsin(float degrees); /* #Sin#degrees */
void _fspriteviewmode(int32_t sprite, int32_t view_mode); /* SpriteViewMode%sprite%view_mode */
float _fsqr(float float_val); /* #Sqr#float */
void _fstopchannel(int32_t channel); /* StopChannel%channel */
BBStr * _fstring(BBStr * string, int32_t repeat); /* $String$string%repeat */
int32_t _fstringwidth(BBStr * string); /* %StringWidth$string */
void _fterraindetail(int32_t terrain, int32_t detail_level, int32_t morph); /* TerrainDetail%terrain%detail_level%morph=0 */
void _fterrainshading(int32_t terrain, int32_t enable); /* TerrainShading%terrain%enable */
void _ftext(int32_t x, int32_t y, BBStr * text, int32_t centre_x, int32_t centre_y); /* Text%x%y$text%centre_x=0%centre_y=0 */
void _ftextureblend(int32_t texture, int32_t blend); /* TextureBlend%texture%blend */
void _ftexturecoords(int32_t texture, int32_t coords); /* TextureCoords%texture%coords */
void _ftexturefilter(BBStr * match_text, int32_t texture_flags); /* TextureFilter$match_text%texture_flags=0 */
float _ftformedx(void); /* #TFormedX */
float _ftformedy(void); /* #TFormedY */
float _ftformedz(void); /* #TFormedZ */
void _ftformnormal(float x, float y, float z, int32_t source_entity, int32_t dest_entity); /* TFormNormal#x#y#z%source_entity%dest_entity */
void _ftformpoint(float x, float y, float z, int32_t source_entity, int32_t dest_entity); /* TFormPoint#x#y#z%source_entity%dest_entity */
void _ftformvector(float x, float y, float z, int32_t source_entity, int32_t dest_entity); /* TFormVector#x#y#z%source_entity%dest_entity */
int32_t _ftotalvidmem(void); /* %TotalVidMem */
void _ftranslateentity(int32_t entity, float x, float y, float z, int32_t global); /* TranslateEntity%entity#x#y#z%global=0 */
BBStr * _ftrim(BBStr * string); /* $Trim$string */
int32_t _ftrisrendered(void); /* %TrisRendered */
void _fturnentity(int32_t entity, float pitch, float yaw, float roll, int32_t global); /* TurnEntity%entity#pitch#yaw#roll%global=0 */
void _fupdatenormals(int32_t mesh); /* UpdateNormals%mesh */
void _fupdateworld(float elapsed_time); /* UpdateWorld#elapsed_time=1 */
BBStr * _fupper(BBStr * string); /* $Upper$string */
void _fvertexcoords(int32_t surface, int32_t index, float x, float y, float z); /* VertexCoords%surface%index#x#y#z */
void _fvertextexcoords(int32_t surface, int32_t index, float u, float v, float w, int32_t coord_set); /* VertexTexCoords%surface%index#u#v#w=1%coord_set=0 */
float _fvertexx(int32_t surface, int32_t index); /* #VertexX%surface%index */
float _fvertexz(int32_t surface, int32_t index); /* #VertexZ%surface%index */
void _fwritebyte(int32_t stream, int32_t byte); /* WriteByte%stream%byte */
int32_t _fwritebytes(int32_t bank, int32_t file, int32_t offset, int32_t count); /* %WriteBytes%bank%file%offset%count */
int32_t _fwritefile(BBStr * filename); /* %WriteFile$filename */
void _fwritefloat(int32_t stream, float float_val); /* WriteFloat%stream#float */
void _fwriteint(int32_t stream, int32_t int_val); /* WriteInt%stream%int */
void _fwriteline(int32_t stream, BBStr * string); /* WriteLine%stream$string */
void _fwritestring(int32_t stream, BBStr * string); /* WriteString%stream$string */

#endif /* VOG_BB_RUNTIME_H */
