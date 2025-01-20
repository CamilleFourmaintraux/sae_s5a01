Vagrant.configure("2") do |config|
    config.vm.box = "debian/bookworm64"
    config.vm.define "sae"
  
    config.vm.provider "virtualbox" do |vb|
      vb.memory = "2048"
      vb.cpus = 2
    end
  
    config.vm.provision "shell", inline: <<-SHELL
      sudo apt-get update
      
      sudo apt-get install -y apt-transport-https ca-certificates curl software-properties-common
      
      curl -fsSL https://download.docker.com/linux/debian/gpg | sudo apt-key add -
      sudo add-apt-repository "deb [arch=amd64] https://download.docker.com/linux/debian $(lsb_release -cs) stable"
      
      sudo apt-get update
      sudo apt-get install -y docker-ce
  
      sudo usermod -aG docker vagrant
    SHELL
  
    config.vm.synced_folder ".", "/home/vagrant/app"
  end