/******************************************************
 *
 * doublechord - implementation file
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


/*
 *
 *  - doublechord selection
 *
 * select a connection, and press Ctrl-D
 *   the connection will be duplicated to the right (if possible)
 *
 */

#include "m_pd.h"

#include "g_canvas.h"
#include "m_imp.h"

#include <string.h>
#include <stdlib.h>
#include <limits.h>
/* ------------------------- doublechord ---------------------------- */
/* ------------ utilities ---------- */

static t_gotfn dupfun = 0;

static t_gobj* index2glist(const t_glist*glist, int index) {
    t_gobj*obj=glist->gl_list;
    while(index-->0 && obj) {
      obj=obj->g_next;
    }
    return obj;
}

static int canvas_do_doublechord(t_canvas *x) {
  t_editor *ed = x->gl_editor;
  if (!ed->e_selectedline) {
    return 0;
  }
  #if 0
  t_gobj*obj1 = index2glist(x, ed->e_selectline_index1);
  t_gobj*obj2 = index2glist(x, ed->e_selectline_index2);
  if(obj1 && obj2) {
    post("selected line %p[%d] -> %p[%d]",
         obj1, ed->e_selectline_outno, 
         obj2, ed->e_selectline_inno
         );
  }
  #else
  int outno = ed->e_selectline_outno + 1;
  int inno = ed->e_selectline_inno + 1;
  t_atom ap[4];
  SETFLOAT(ap+0, ed->e_selectline_index1);
  SETFLOAT(ap+1, outno);
  SETFLOAT(ap+2, ed->e_selectline_index2);
  SETFLOAT(ap+3, inno);
  pd_typedmess(x, gensym("connect"), 5, ap);
  ed->e_selectline_outno = outno;
  ed->e_selectline_inno = inno;
  #endif
  return 1;
}
static void canvas_doublechord(t_canvas *x) {
  if (!canvas_do_doublechord(x)) {
    dupfun(x);
  }
}

void doublechord_setup(void)
{
  if(NULL==canvas_class)return;
  if(NULL!=dupfun)return;

  post("double-chord");
  post("============");

  dupfun = zgetfn(&canvas_class, gensym("duplicate"));
  if(NULL!=dupfun) {
    class_addmethod(canvas_class, (t_method)dupfun, gensym("duplicate doublechord"), 0);
  }
  class_addmethod(canvas_class, (t_method)canvas_doublechord, gensym("duplicate"), 0);
}
