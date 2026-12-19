trait Tagged {
    fn code(&self) -> &'static str { "trait-default" }
}
struct Inner;
impl Inner {
    fn code(&self) -> &'static str { "inner-inherent" }
}
impl Tagged for Inner {}
struct Wrapper(Inner);
impl std::ops::Deref for Wrapper {
    type Target = Inner;
    fn deref(&self) -> &Inner { &self.0 }
}
impl Wrapper {
    fn code(&self) -> &'static str { "wrapper-inherent" }
}
fn main() {
    let w = Wrapper(Inner);
    println!("dot={}", w.code());
    println!("inner={}", (&*w).code());
    println!("trait={}", Tagged::code(&*w));
}
