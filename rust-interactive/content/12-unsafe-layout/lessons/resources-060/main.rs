#[repr(C)]
union Bits { unsigned: u32, signed: i32 }
fn main() {
    let mut bits = Bits { unsigned: 7 };
    // SAFETY: 两个字段从同一偏移开始，u32 的写入覆盖 i32 所需的全部字节。
    println!("signed={}", unsafe { bits.signed });
    bits.signed = -3;
    // SAFETY: 读取刚写入的 i32，值已初始化。
    println!("signed after={}", unsafe { bits.signed });
}
