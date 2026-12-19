use std::ffi::OsString;

fn main() {
    let valid = OsString::from("notes.txt");
    println!("valid={:?}", valid.to_str());
    #[cfg(unix)]
    {
        use std::os::unix::ffi::OsStringExt;
        let native = OsString::from_vec(vec![b'a', 255]);
        println!("native_utf8={:?}", native.to_str());
        println!("lossy={}", native.to_string_lossy());
        println!("raw_bytes={:?}", native.into_vec());
    }
    #[cfg(not(unix))]
    println!("native byte example requires Unix");
}
