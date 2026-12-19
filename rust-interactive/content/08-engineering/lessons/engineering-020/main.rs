fn root() -> i32 { 10 }
mod branch {
    fn local() -> i32 { 2 }
    pub mod leaf {
        pub fn read() -> i32 { crate::root() + super::local() + self::extra() }
        fn extra() -> i32 { 1 }
    }
}
fn main() { println!("{}", branch::leaf::read()); }
