mod inner {
    pub fn path() -> &'static str {
        module_path!()
    }
}

mod a {
    pub mod b {
        pub fn path() -> &'static str {
            module_path!()
        }
    }
}

fn main() {
    println!("{}", module_path!());
    println!("{}", inner::path());
    println!("{}", a::b::path());
}
