#[derive(Clone, Copy)]
pub struct Derived<'a, T> { pub value: &'a T }
pub struct Manual<'a, T> { pub value: &'a T }
impl<T> Copy for Manual<'_, T> {}
impl<T> Clone for Manual<'_, T> { fn clone(&self) -> Self { *self } }
fn require_copy<T: Copy>() {}
fn main() {
    require_copy::<Manual<'static, String>>();
    let text = String::from("draft");
    let view = Manual { value: &text };
    let saved = view;
    println!("saved={} original={}", saved.value, view.value);
}
