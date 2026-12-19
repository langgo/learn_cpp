mod outer {
    pub(in crate::outer) fn local() -> i32 { 3 }
    mod inner { pub(super) fn value() -> i32 { super::local() } }
    pub(crate) fn result() -> i32 { inner::value() }
}
fn main() { println!("{}", outer::result()); }
