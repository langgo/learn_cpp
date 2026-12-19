enum Parcel<T> {
    Full(T),
    Empty,
}
fn main() {
    let empty: Parcel<u32> = Parcel::Empty;
    let full = Parcel::Full(8_u32);
    println!("empty={}", matches!(empty, Parcel::Empty));
    if let Parcel::Full(value) = full {
        println!("full={value}");
    }
}
