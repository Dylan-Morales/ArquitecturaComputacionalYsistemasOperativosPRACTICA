#!/bin/bash
echo "=== 1. Paquetes base ==="
sudo apt update
sudo apt install -y zsh git curl wget neovim bat lsd

mkdir -p ~/.local/bin
ln -sf /usr/bin/batcat ~/.local/bin/bat
export PATH="$HOME/.local/bin:$PATH"

echo "=== 2. Zsh como shell por defecto ==="
chsh -s "$(which zsh)"

echo "=== 3. Oh My Zsh ==="
if [ ! -d "$HOME/.oh-my-zsh" ]; then
  RUNZSH=no CHSH=no sh -c "$(curl -fsSL https://raw.githubusercontent.com/ohmyzsh/ohmyzsh/master/tools/install.sh)"
else
  echo "Oh My Zsh ya esta instalado"
fi

ZSH_CUSTOM="${ZSH_CUSTOM:-$HOME/.oh-my-zsh/custom}"

echo "=== 4. Powerlevel10k ==="
if [ ! -d "$ZSH_CUSTOM/themes/powerlevel10k" ]; then
  git clone --depth=1 https://github.com/romkatv/powerlevel10k.git "$ZSH_CUSTOM/themes/powerlevel10k"
fi
sed -i 's|^ZSH_THEME=.*|ZSH_THEME="powerlevel10k/powerlevel10k"|' ~/.zshrc

echo "=== 5. Plugins: resaltador de sintaxis y autocompletado ==="
if [ ! -d "$ZSH_CUSTOM/plugins/zsh-syntax-highlighting" ]; then
  git clone https://github.com/zsh-users/zsh-syntax-highlighting.git "$ZSH_CUSTOM/plugins/zsh-syntax-highlighting"
fi
if [ ! -d "$ZSH_CUSTOM/plugins/zsh-autosuggestions" ]; then
  git clone https://github.com/zsh-users/zsh-autosuggestions.git "$ZSH_CUSTOM/plugins/zsh-autosuggestions"
fi

sed -i 's|^plugins=.*|plugins=(git sudo zsh-autosuggestions zsh-syntax-highlighting)|' ~/.zshrc

echo "=== 6. PATH y alias para bat y lsd ==="
if ! grep -q "alias ls='lsd'" ~/.zshrc; then
  tee -a ~/.zshrc > /dev/null << 'EOF'

export PATH="$HOME/.local/bin:$PATH"
alias cat='bat'
alias ls='lsd'
alias ll='lsd -l'
alias la='lsd -la'
alias lt='lsd --tree'
EOF
fi

echo
echo "=== Comprobaciones ==="
zsh --version
nvim --version | head -1
bat --version
lsd --version
grep '^ZSH_THEME' ~/.zshrc
grep '^plugins' ~/.zshrc

echo
echo "Listo. Falta un paso manual: abre zsh y ejecuta el asistente del tema:"
echo "    zsh"
echo "    p10k configure"
echo "(si cambiaste de shell por defecto, cierra sesion y vuelve a entrar)"
