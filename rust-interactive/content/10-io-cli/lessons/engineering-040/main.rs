use std::ffi::OsString;
fn main() {
    println!("{}", OsString::from("text").into_string().unwrap());
    #[cfg(unix)] {
        use std::os::unix::ffi::OsStringExt;
        let raw = OsString::from_vec(vec![0xff]);
        match raw.into_string() {
            Ok(_) => println!("valid"),
            Err(value) => println!("preserved={}", value.into_vec() == [0xff]),
        }
    }
}
