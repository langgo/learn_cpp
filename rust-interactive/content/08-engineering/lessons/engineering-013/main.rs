#![deny(unexpected_cfgs)]

#[cfg(any())]
fn removed() { missing(); }

#[cfg_attr(all(), derive(Debug))]
struct Slot { index: u8 }

fn main() {
    #[cfg(any())]
    missing();
    println!("{}", cfg!(any()));
    let slot = Slot { index: 3 };
    println!("slot={slot:?} index={}", slot.index);
    println!("report={}", cfg!(feature = "report"));
}
