use std::path::PathBuf;
fn main() {
    let extension = "gz";
    for raw in ["report.tar", ""] {
        let mut replaced = PathBuf::from(raw);
        let mut appended = PathBuf::from(raw);
        let set = replaced.set_extension(extension);
        let add = appended.add_extension(extension);
        println!("input={raw:?} set={set}:{replaced:?} add={add}:{appended:?}");
    }
}
