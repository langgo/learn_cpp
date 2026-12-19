use std::rc::Rc;
fn main() {
    let first = Rc::new(String::from("solo"));
    let second = Rc::clone(&first);
    let none = Rc::into_inner(first);
    println!("none_is_none={} second={}", none.is_none(), second);
    let taken = Rc::into_inner(second);
    println!("taken={taken:?}");
}
