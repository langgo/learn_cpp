use std::any::{Any, TypeId, type_name};
fn main() {
    let number = 42_i32;
    let value: &dyn Any = &number;
    println!("is_i32={} matched={}", value.is::<i32>(), value.downcast_ref::<i32>().is_some());
    let text = String::from("hi");
    let view: &dyn Any = &text;
    println!("text_is_i32={}", view.is::<i32>());
    println!("type_name={} same_id={}", type_name::<i32>(), TypeId::of::<i32>() == TypeId::of::<i32>());
}
