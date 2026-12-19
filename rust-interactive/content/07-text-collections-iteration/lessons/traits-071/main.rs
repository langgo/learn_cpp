fn main() {
    let bytes = [1u8, 2, 3, 4, 5];
    let exact: Result<[u8; 4], _> = bytes[..4].try_into();
    println!("exact={:?}", exact.unwrap());

    let short: Result<[u8; 4], _> = bytes[..3].try_into();
    println!("short_err={}", short.is_err());

    let long: Result<[u8; 4], _> = bytes[..].try_into();
    println!("long_err={}", long.is_err());
}
