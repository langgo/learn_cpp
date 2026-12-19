struct Limits { max: u32, min: u32 }
fn explicit() -> u32 { println!("explicit"); 20 }
fn base() -> Limits { println!("base"); Limits { max: 10, min: 1 } }
fn main() {
    let _function = explicit as fn() -> u32;
    let next = Limits { max: explicit(), ..base() };
    println!("next={} {}", next.max, next.min);
    let original = Limits { max: 10, min: 1 };
    let copied_fields = Limits { max: 21, ..original };
    println!("copied={} {} original={} {}", copied_fields.max, copied_fields.min, original.max, original.min);
}
