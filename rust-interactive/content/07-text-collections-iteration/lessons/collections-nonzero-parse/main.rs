use std::num::NonZeroU16;
fn main() {
    let zero = "0".parse::<NonZeroU16>();
    let ordinary = "0".parse::<u16>();
    let port = "8080".parse::<NonZeroU16>().expect("fixed nonzero port");
    println!("zero_error={} ordinary={ordinary:?} port={}", zero.is_err(), port.get());
}
