struct Fields<'a> { key: &'a str, value: &'a str }
impl<'a> TryFrom<&'a str> for Fields<'a> {
    type Error = &'static str;
    fn try_from(input: &'a str) -> Result<Self, Self::Error> {
        let (key, value) = input.split_once('=').ok_or("missing =")?;
        Ok(Self { key, value })
    }
}
fn main() {
    let input = String::from("mode=fast");
    let fields = Fields::try_from(input.as_str()).expect("fixed setting");
    println!("key={} value={}", fields.key, fields.value);
}
