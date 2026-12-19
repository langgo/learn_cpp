use std::fmt;

struct Holder<'a> {
    args: fmt::Arguments<'a>,
}

fn main() {
    let name = String::from("batch");
    let args = format_args!("[{name}]");
    println!("args = {args}");
    let owned = format!("[{name}]");
    println!("owned = {owned}");
    let holder = Holder { args: format_args!("[{name}]") };
    println!("field = {}", holder.args);
}
