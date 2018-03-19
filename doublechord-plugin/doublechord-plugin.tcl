# META helper plugin for doublechord-selection
# META DESCRIPTION adds menu to tell the 'doublechord' library to doit
# META AUTHOR IOhannes m zmölnig <zmoelnig@umlaeute.mur.at>
# META VERSION 0.1

package require pdwindow 0.1
namespace eval ::iem::punish::doublechord:: {
    proc shiftstate {winid state} {
        set ::iem::punish::doublechord::state($winid) $state
        if { $state } {} {unset ::iem::punish::doublechord::state($winid)}
    }
    proc delete {winid key} {
        if [info exists ::iem::punish::doublechord::state($winid)] {
            ::pd_menucommands::menu_send_float $winid deletechord $::iem::punish::doublechord::state($winid)
        } else {
            ::pd_bindings::sendkey $winid 1 $key "" 0
        }
    }
    proc register {} {
        # attempt to load the 'doublechord' library from iem::punish
        # (that does all the work)
        set lib [string map {" " "\\ "} [file join $::current_plugin_loadpath doublechord]]
        pdsend "pd-_float_template declare -lib $lib"

        bind all <Key-Delete> "::iem::punish::doublechord::delete %W Delete"
        bind all <Key-BackSpace> "::iem::punish::doublechord::delete %W BackSpace"
        bind all <KeyPress-Shift_L> {::iem::punish::doublechord::shiftstate %W -1}
        bind all <KeyPress-Shift_R> {::iem::punish::doublechord::shiftstate %W 1}
        bind all <KeyRelease-Shift_L> {::iem::punish::doublechord::shiftstate %W 0}
        bind all <KeyRelease-Shift_R> {::iem::punish::doublechord::shiftstate %W 0}

        pdtk_post "loaded iem::punish::doublechord-plugin\n"
    }
}


::iem::punish::doublechord::register
