use std::{panic::catch_unwind, sync::Once};
fn main() {
    let once = Once::new();
    let first = catch_unwind(|| once.call_once(|| { panic!("first"); }));
    println!("first_failed={}", first.is_err());
    let ordinary = catch_unwind(|| once.call_once(|| println!("ordinary")));
    println!("ordinary_failed={}", ordinary.is_err());
    once.call_once_force(|state| println!("poisoned={}", state.is_poisoned()));
    once.call_once(|| println!("repeat"));
    println!("completed={}", once.is_completed());
}
