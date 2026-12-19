pub fn helper() -> i32 { 42 }
#[macro_export]
macro_rules! answer { () => { $crate::helper() }; }
#[macro_export]
macro_rules! call_site { () => { helper() }; }
