#[non_exhaustive]
pub enum Mode {
    Fast,
    Sized { width: u16 },
}

impl Mode {
    pub fn width(&self) -> u16 {
        match self {
            Self::Fast => 0,
            Self::Sized { width } => *width,
        }
    }
}
