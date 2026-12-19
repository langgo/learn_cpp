mod private {
    pub trait Sealed {}
}
pub trait Public: private::Sealed {
    fn label(&self) -> String;
}
pub struct Allowed;
impl private::Sealed for Allowed {}
impl Public for Allowed {
    fn label(&self) -> String { String::from("allowed") }
}
pub struct Blocked;
