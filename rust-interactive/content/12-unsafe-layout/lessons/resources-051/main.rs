fn main() {
    let value = 7i32;
    let pointer = &raw const value;
    let empty: *const i32 = std::ptr::null();
    println!("pointer null={}; empty null={}", pointer.is_null(), empty.is_null());
}
