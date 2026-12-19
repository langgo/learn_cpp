struct Small(u8);
impl TryFrom<u16> for Small {
    type Error = &'static str;
    fn try_from(value: u16) -> Result<Self, Self::Error> {
        match u8::try_from(value) {
            Ok(number) => Ok(Self(number)),
            Err(_) => Err("too large"),
        }
    }
}
fn into_small<T: TryInto<Small>>(input: T) -> Result<Small, T::Error> {
    input.try_into()
}

fn main() {
    let result = into_small(200_u16);
    match result {
        Ok(value) => println!("ok={}", value.0),
        Err(error) => println!("error={error}"),
    }
    let same: Result<Small, std::convert::Infallible> = into_small(Small(9));
    match same {
        Ok(value) => println!("same={}", value.0),
        Err(_) => println!("same conversion failed"),
    }

    let widened: Result<u16, std::convert::Infallible> = u16::try_from(5_u8);
    println!("widened={}", widened.unwrap());

}
