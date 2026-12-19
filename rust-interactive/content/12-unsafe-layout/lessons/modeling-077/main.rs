use std::mem::{offset_of, size_of};
#[repr(C)]
struct Padded {
    tag: u8,
    len: u32,
}
#[repr(C, packed)]
struct Packed {
    tag: u8,
    len: u32,
}
fn main() {
    println!("padded size={} tag={} len={}", size_of::<Padded>(), offset_of!(Padded, tag), offset_of!(Padded, len));
    println!("packed size={} tag={} len={}", size_of::<Packed>(), offset_of!(Packed, tag), offset_of!(Packed, len));
}
