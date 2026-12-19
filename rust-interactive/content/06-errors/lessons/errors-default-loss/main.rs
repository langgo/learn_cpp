fn main() {
    let empty: Result<String, &str> = Ok(String::new());
    let failed: Result<String, &str> = Err("missing");
    println!("before={:?} {:?}", empty.as_ref(), failed.as_ref());
    println!("empty={:?}; failed={:?}", empty.unwrap_or_default(), failed.unwrap_or_default());
}
