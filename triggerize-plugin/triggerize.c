/******************************************************
 *
 * triggerize - implementation file
 *
 * copyleft (c) IOhannes m zmölnig
 *
 *   2016:forum::für::umläute:2016
 *
 *   institute of electronic music and acoustics (iem)
 *
 ******************************************************
 *
 * license: GNU General Public License v.2 (or later)
 *
 ******************************************************/

#include "m_pd.h"

#include "g_canvas.h"
#include "m_imp.h"

#define MARK() post("%s:%d\t%s", __FILE__, __LINE__, __FUNCTION__)

static int glist_suspend_editor(t_glist*glist) {
  int wanteditor = (NULL != glist->gl_editor);
  MARK();
  canvas_destroy_editor(glist);
  MARK();
  return wanteditor;
}

static void glist_resume_editor(t_glist*glist, int wanteditor) {
  MARK();
  if(wanteditor) {
    canvas_create_editor(glist);
  }
  MARK();
  glist_redraw(glist);
  MARK();
}
t_gobj*glist_getlast(t_glist*cnv) {
  t_gobj*result=NULL;
  for(result=cnv->gl_list; result->g_next;) result=result->g_next;
  return result;
}
/* ------------------------- triggerize ---------------------------- */
static int triggerize_line(t_glist*x) {
  t_editor*ed=x->gl_editor;
  int src_obj, src_out, dst_obj ,dst_in;
  t_gobj *src = 0, *dst = 0;
  t_binbuf*b=0;
  int posx=100, posy=100;
  t_object*stub=0;
  t_pd *boundx = s__X.s_thing, *boundn = s__N.s_thing;
  s__X.s_thing = &x->gl_pd;
  s__N.s_thing = &pd_canvasmaker;

  MARK();
  post("x: %p", x);
  post("editor: %p", x->gl_editor);
  if(!ed->e_selectedline)
    return 0;
  src_obj=ed->e_selectline_index1;
  src_out=ed->e_selectline_outno;
  dst_obj=ed->e_selectline_index2;
  dst_in =ed->e_selectline_inno;
  for (src = x->gl_list; src_obj; src = src->g_next, src_obj--)
    if (!src->g_next) goto bad;
  for (dst = x->gl_list; dst_obj; dst = dst->g_next, dst_obj--)
    if (!dst->g_next) goto bad;
  src_obj=ed->e_selectline_index1;
  dst_obj=ed->e_selectline_index2;

  if(1) {
    t_object*obj1=pd_checkobject(&src->g_pd);
    t_object*obj2=pd_checkobject(&dst->g_pd);
    if(obj1 && obj2) {
      posx=(obj1->te_xpix+obj2->te_xpix)>>1;
      posy=(obj1->te_ypix+obj2->te_ypix)>>1;
    }
  }



  b=binbuf_new();
  binbuf_addv(b,"ssii", gensym("#X"), gensym("obj"), posx, posy);
  if(obj_issignaloutlet(src, src_out))
    binbuf_addv(b,"s", gensym("+~"));
  else
    binbuf_addv(b,"ss", gensym("t"), gensym("a"));
  binbuf_addsemi(b);
  binbuf_eval(b, 0, 0, 0);
  binbuf_free(b);b=0;

  stub=glist_getlast(x);

  obj_disconnect(src, src_out, dst, dst_in);
  obj_connect(src, src_out, stub, 0);
  obj_connect(stub, 0, dst, dst_in);

  s__X.s_thing = boundx;
  s__N.s_thing = boundn;

  return 1;
 bad:
  return 0;
}

static void canvas_do_triggerize(t_glist*cnv) {
  /*
   * no selection: remove all fan-outs
   * selected msg-connection: insert [t a]
   * selected sig-connection: insert [pd nop~]
   * selected [trigger]: if fan-outs, remove them
   * selected [trigger]: if no fan-outs, add left-most "a" outlet
   * selected objects: remove fan-outs
   */
  MARK();
  if(triggerize_line(cnv))return;
}
static void canvas_triggerize(t_glist*cnv) {
  int dspstate, editFrom=0;
  post("triggerize %p", cnv);
  if(NULL == cnv)return;

  /* suspend system */
  dspstate = canvas_suspend_dsp();
  //  editFrom=glist_suspend_editor(cnv);

  canvas_do_triggerize(cnv);

  /* restore state */
  glist_resume_editor(cnv, editFrom);
  canvas_redraw(cnv);
  canvas_resume_dsp(dspstate);
}

void triggerize_setup(void)
{
  if(NULL==canvas_class)return;
  post("triggerize - insert [trigger] ad lib.");

  if(NULL==zgetfn(&canvas_class, gensym("triggerize")))
    class_addmethod(canvas_class, (t_method)canvas_triggerize, gensym("triggerize"), 0);

}
