#[derive(Clone)]
pub struct Preview<'a> { pub text: &'a String }
fn require_clone<T: Clone>() {}
fn main() {
    require_clone::<Preview<'static>>();
    println!("clone_bound=true");
}
