/* Drives upstream SWFModernRuntime c2486fd without SDL. Build and results: ../2026-12-upstream-review.md, "How this was checked".
 * Usage: ./t 7 (interner), 2 (var), 3 (_root), 4 (tf.text), 8 (table growth). */
#include <recomp.h>
#include <action.h>
#include <variables.h>
#include <objects.h>
#include <heap.h>
#include <utils.h>
#include <TextField.h>
#include <TextFormat.h>
#include <initial_strings_decls.h>
#include <string.h>
#include "initial_strings.hpp"
#define NI (sizeof(initial_strings)/sizeof(*initial_strings))
char* own[]={"o","k","xx","outer","text1","score "};
enum{O=NI+1,K,X,OUTER,T1,SC,MAXID};
char* str_table_g[MAXID]; u32 str_len_g[MAXID];
SWFAppContext ctx, *app_context=&ctx;
void Sound_destroy(){} void Sound_loadSound(){} void Sound_new(){} void Sound_start(){}
void flashbang_set_display_scale(){} u16 swfGetBitmapId(SWFAppContext*a,u32 i){return 0;} u16 swfGetExportedChar(SWFAppContext*a,u32 i){return 0;}
static void S_(int id){PUSH_STR_ID(str_table_g[id],id,str_len_g[id]);}
static void key(void){ S_(K); PUSH_INT(1); actionAdd2(app_context);} // "k"+1
int main(int c,char**v){
 setvbuf(stdout,0,_IONBF,0);
 for(int i=0;i<NI;i++)str_table_g[i+1]=(char*)initial_strings[i];
 for(int i=O;i<MAXID;i++)str_table_g[i]=own[i-O];
 for(int i=1;i<MAXID;i++)str_len_g[i]=strlen(str_table_g[i]);
 ctx.str_table=str_table_g; ctx.str_len_table=str_len_g; ctx.max_string_id=MAXID; ctx.version=8;
 heap_init(app_context,1ull<<30);
 STACK=(char*)HALLOC(INITIAL_STACK_SIZE); SP=INITIAL_SP;
 initActions(app_context); initMap(app_context);
 int t=atoi(v[1]);
 if(t==1){ puts("A: o[\"k\"+1]=5; <other string work>; trace(o[\"k\"+1])");
  ASObject*o=allocObject(app_context); retainObject(o);
  ActionVar cv; cv.type=ACTION_STACK_VALUE_OBJECT; cv.object=ctx.Object_constructor; setProperty(app_context,o,STR_ID_CONSTRUCTOR,NULL,0,&cv);
  PUSH_OBJ(o); key(); PUSH_INT(5); actionSetMember(app_context);
  PUSH_OBJ(o); key(); actionGetMember(app_context); printf(" immediately: "); actionTrace(app_context);
  if(c>2){S_(SC); PUSH_INT(7); actionAdd2(app_context); printf(" other: "); actionTrace(app_context);}
  PUSH_INT(1);PUSH_INT(2);PUSH_INT(3);PUSH_INT(4);POP();POP();POP();POP();
  PUSH_OBJ(o); key(); actionGetMember(app_context); printf(" later: "); actionTrace(app_context);
  for(size_t i=MAXID;i<ctx.all_strings.length;i++)printf(" id %zu = '%s'\n",i,((String*)ctx.all_strings.data[i])->str);
 }
 if(t==2){ puts("B: function f(){ var xx; xx = 5; } f(); trace(xx)  (SWF without registers)");
  ctx.scope_top_obj+=1;
  S_(X); actionDefineLocal2(app_context); S_(X); PUSH_INT(5); actionSetVariable(app_context);
  ActionVar r; getPropertyVar(app_context,ctx.scope_chain[ctx.scope_top_obj],X,NULL,0,&r); printf(" local scope xx undefined? %d\n",IS_UNDEFINED(r));
  ctx.scope_top_obj-=1; S_(X); actionGetVariable(app_context); printf(" after return, timeline sees xx = "); actionTrace(app_context);}
 if(t==3){ puts("C: xx = 5; trace(_root.xx)");
  S_(X);PUSH_INT(5);actionSetVariable(app_context);
  S_(STR_ID_ROOT);actionGetVariable(app_context);S_(X);actionGetMember(app_context);actionTrace(app_context);}
 if(t==4||t==5){ ctx.TextField_prototype=allocObject(app_context); ctx.TextField_constructor=ctx.Object_constructor;
  ASObject*tf=TextField_create(app_context); ActionVar a,b;
  S_(SC);PUSH_INT(10);actionAdd2(app_context);popVar(app_context,&a);
  printf("D: tf.text = \"score \" + 10 (id %u, table size %d)\n",a.string_id,(int)MAXID);
  if(t==5){ PUSH_INT(42); popVar(app_context,&a); printf(" text = 42 -> string_id used %u\n",a.string_id); }
  TextField_setMember(app_context,tf,STR_ID_text,&a); TextField_getMember(app_context,tf,STR_ID_text,&b); printf(" read back: ptr %p len %u\n",b.str,b.str_size);}
 if(t==6){ puts("E: 1000x trace of the same three computed strings"); size_t n=ctx.all_strings.length; FILE*f=stdout;
  for(int i=0;i<1000;i++){S_(SC);PUSH_INT(i%3);actionAdd2(app_context);ActionVar a;popVar(app_context,&a);} printf(" interned entries added: %zu\n",ctx.all_strings.length-n);}
 if(t==7){ puts("A2: o[\"k\"+1]=5; trace(\"score \"+7); then read o[\"k\"+1] one stack level deeper (as in: trace(3 + o[\"k\"+1]))");
  ASObject*o=allocObject(app_context); retainObject(o);
  ActionVar cv; cv.type=ACTION_STACK_VALUE_OBJECT; cv.object=ctx.Object_constructor; setProperty(app_context,o,STR_ID_CONSTRUCTOR,NULL,0,&cv);
  PUSH_OBJ(o); key(); PUSH_INT(5); actionSetMember(app_context);
  PUSH_INT(3); PUSH_OBJ(o); key(); actionGetMember(app_context); printf(" deeper, before other strings: "); actionTrace(app_context); POP();
  S_(O);S_(SC); PUSH_INT(7); actionAdd2(app_context); printf(" other: "); actionTrace(app_context); POP();
  PUSH_INT(3); PUSH_OBJ(o); key(); actionGetMember(app_context); printf(" deeper, after: "); actionTrace(app_context); POP();
  for(size_t i=MAXID;i<ctx.all_strings.length;i++)printf(" id %zu = '%s'\n",i,((String*)ctx.all_strings.data[i])->str);}
 if(t==8){ size_t n=ctx.all_strings.length; for(int i=0;i<1000;i++){ int d=i%5; for(int j=0;j<d;j++){PUSH_INT(j);} S_(SC);PUSH_INT(i%3);actionAdd2(app_context);ActionVar a;popVar(app_context,&a); for(int j=0;j<d;j++){POP();} } printf("E2: 1000 concats, 3 distinct results + 3 digits, varying stack depth: interned entries added %zu\n",ctx.all_strings.length-n);}
 fflush(stdout); _exit(0);}
